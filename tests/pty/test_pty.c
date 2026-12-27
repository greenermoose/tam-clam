/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Interactive C tests over a pseudo-terminal (plans/P3-interactive.md).
 * Uses POSIX posix_openpt/grantpt/unlockpt/ptsname; needs no Python/expect. */
#define _XOPEN_SOURCE 700
#include <errno.h>
#include <fcntl.h>
#include <poll.h>
#include <signal.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <termios.h>
#include <time.h>
#include <unistd.h>

#include "../check.h"
#include "pty-settle.h"

static void sleep_ms(int ms)
{
	struct timespec ts = {.tv_sec = ms / 1000, .tv_nsec = (ms % 1000) * 1000000L};
	(void)nanosleep(&ts, NULL);
}

/* NAME=VALUE pairs the next pty_start_opts() sets in the shell's
 * environment, after clearing what the hints depend on (a test run inside
 * tam-last must not inherit footer mode). NULL-terminated, or NULL. */
static const char *const *pty_extra_env;

struct pty_sess {
	int master;
	pid_t pid;
	unsigned long long target; /* bytes the shell must have read */
	char out[32768];
	size_t out_len;
};

static int pty_start_opts(struct pty_sess *s, const char *shell_path,
			  const char *term, const char *histfile, bool priv,
			  const char *home, bool no_rc)
{
	memset(s, 0, sizeof(*s));
	int m = posix_openpt(O_RDWR | O_NOCTTY);
	if (m < 0)
		return -1;
	if (grantpt(m) < 0 || unlockpt(m) < 0) {
		close(m);
		return -1;
	}
	const char *sname = ptsname(m);
	if (!sname) {
		close(m);
		return -1;
	}
	struct winsize ws = {.ws_row = 24, .ws_col = 80};
	(void)ioctl(m, TIOCSWINSZ, &ws);

	pid_t pid = fork();
	if (pid < 0) {
		close(m);
		return -1;
	}
	if (pid == 0) {
		close(m);
		if (setsid() < 0)
			_exit(126);
		int sl = open(sname, O_RDWR);
		if (sl < 0)
			_exit(126);
		dup2(sl, STDIN_FILENO);
		dup2(sl, STDOUT_FILENO);
		dup2(sl, STDERR_FILENO);
		if (sl > 2)
			close(sl);
		setenv("PS1", "CLAM$ ", 1);
		setenv("PS2", "CLAM> ", 1);
		setenv("TERM", term ? term : "xterm-256color", 1);
		unsetenv("NO_COLOR");
		unsetenv("WAYLAND_DISPLAY");
		unsetenv("DISPLAY");
		unsetenv("TERM_PROGRAM");
		unsetenv("TAM_LAST_FOOTER");
		unsetenv("TAM_CLAM_HINTS");
		unsetenv("TMUX");
		/* No action files of the person running the tests. */
		setenv("TAMLINUX_ACTIONS_FILE", "/nonexistent/actions", 1);
		setenv("XDG_DATA_HOME", "/nonexistent/data", 1);
		for (size_t e = 0; pty_extra_env && pty_extra_env[e]; e++)
			(void)putenv((char *)pty_extra_env[e]);
		if (histfile)
			setenv("HISTFILE", histfile, 1);
		else
			setenv("HISTFILE", "", 1);
		if (home)
			setenv("HOME", home, 1);
		char *args[4] = {"tam-clam"};
		size_t count = 1;
		if (priv)
			args[count++] = "--private";
		if (no_rc)
			args[count++] = "--norc";
		execv(shell_path, args);
		_exit(127);
	}
	s->master = m;
	s->pid = pid;
	return 0;
}

static int pty_start(struct pty_sess *s, const char *shell_path, const char *term)
{
	return pty_start_opts(s, shell_path, term, NULL, false, NULL, true);
}

static int pty_send(struct pty_sess *s, const char *data, size_t len)
{
	size_t off = 0;
	s->target = pty_bytes_read(s->pid) + len;
	while (off < len) {
		ssize_t n = write(s->master, data + off, len - off);
		if (n < 0) {
			if (errno == EINTR)
				continue;
			return -1;
		}
		off += (size_t)n;
	}
	return 0;
}

static bool pty_wait_after(struct pty_sess *s, const char *first,
			   const char *second, int timeout_ms)
{
	int elapsed = 0;
	while (elapsed < timeout_ms) {
		char *p = s->out_len > 0 ? strstr(s->out, first) : NULL;
		if (p && (!second || strstr(p + strlen(first), second)))
			return true;
		struct pollfd pfd = {.fd = s->master, .events = POLLIN};
		int r = poll(&pfd, 1, 20);
		if (r < 0) {
			if (errno == EINTR)
				continue;
			return false;
		}
		if (r == 0) {
			elapsed += 20;
			continue;
		}
		char buf[1024];
		ssize_t n = read(s->master, buf, sizeof(buf));
		if (n <= 0)
			break;
		if (s->out_len + (size_t)n < sizeof(s->out)) {
			memcpy(s->out + s->out_len, buf, (size_t)n);
			s->out_len += (size_t)n;
			s->out[s->out_len] = '\0';
		}
	}
	char *p = s->out_len > 0 ? strstr(s->out, first) : NULL;
	return p && (!second || strstr(p + strlen(first), second));
}

/* The shell has started `name` in the foreground, so a control key now
 * reaches that program and not the prompt. */
static bool pty_wait_foreground(struct pty_sess *s, const char *name)
{
	for (int i = 0; i < 2000; i++) {
		char comm[64];
		pid_t group = tcgetpgrp(s->master);
		if (group > 0 && group != s->pid &&
		    pty_proc(group, "comm", comm, sizeof(comm)) &&
		    strncmp(comm, name, strlen(name)) == 0)
			return true;
		sleep_ms(1);
	}
	return false;
}

/* The background job the shell just announced as "[1] PID" has ended. */
static bool pty_wait_job_end(struct pty_sess *s)
{
	const char *at = strstr(s->out, "[1] ");
	pid_t job = at ? (pid_t)atoi(at + 4) : 0;
	CHECK(job > 0);
	for (int i = 0; i < 2000; i++) {
		char stat[256];
		const char *state = pty_proc(job, "stat", stat, sizeof(stat)) ?
			strrchr(stat, ')') : NULL;
		if (!state || state[2] == 'Z')
			return true;
		sleep_ms(1);
	}
	return false;
}

static bool pty_wait_for(struct pty_sess *s, const char *needle, int timeout_ms)
{
	return pty_wait_after(s, needle, NULL, timeout_ms);
}

static void pty_clear_out(struct pty_sess *s)
{
	s->out_len = 0;
	s->out[0] = '\0';
}

/* Let the shell finish its input and take what it drew. */
static void pty_settle(struct pty_sess *s)
{
	int left = 0;
	for (int i = 0; i < 2000; i++) {
		bool done = !ioctl(s->master, TIOCOUTQ, &left) && !left &&
			pty_settled(s->pid, s->target);
		struct pollfd pfd = {.fd = s->master, .events = POLLIN};
		if (poll(&pfd, 1, done ? 0 : 1) > 0)
			(void)pty_wait_for(s, "\xff", 1);
		else if (done)
			return;
	}
	CHECK(!"the shell did not finish its input");
}

/* Leave the menu with a lone Esc: the next drawing is the bare prompt. */
static void pty_escape(struct pty_sess *s)
{
	pty_settle(s);
	pty_clear_out(s);
	CHECK(pty_send(s, "\x1b", 1) == 0);
	CHECK(pty_wait_for(s, "CLAM$ ", 2000));
}

static int pty_finish(struct pty_sess *s)
{
	int status = -1;
	bool reaped = false;
	int waited = 0;
	while (waited < 2000) {
		pid_t r = waitpid(s->pid, &status, WNOHANG);
		if (r == s->pid) {
			reaped = true;
			break;
		}
		struct pollfd pfd = {.fd = s->master, .events = POLLIN};
		if (poll(&pfd, 1, 20) > 0) {
			char drain[256];
			if (read(s->master, drain, sizeof(drain)) <= 0) {
				if (waitpid(s->pid, &status, 0) == s->pid)
					reaped = true;
				break;
			}
		}
		waited += 20;
	}
	if (!reaped) {
		kill(s->pid, SIGKILL);
		(void)waitpid(s->pid, &status, 0);
	}
	close(s->master);
	return (reaped && WIFEXITED(status)) ? WEXITSTATUS(status) : -1;
}

static void test_interactive_xterm(const char *sh)
{
	struct pty_sess s;
	CHECK(pty_start(&s, sh, "xterm-256color") == 0);
	CHECK(pty_wait_for(&s, "CLAM$ ", 2000));

	/* 1. Basic command. */
	pty_clear_out(&s);
	CHECK(pty_send(&s, "printf 'R1:%s\\n' hello-pty\r", 27) == 0);
	CHECK(pty_wait_after(&s, "R1:hello-pty", "CLAM$ ", 2000));

	/* 2. UTF-8 + wide CJK + Left + Backspace. */
	pty_clear_out(&s);
	const char *u = "printf 'R2:%s\\n' \xE6\x97\xA5\xE6\x9C\xAC\xE8\xAA\x9E!\x1b[D\x7f\r";
	CHECK(pty_send(&s, u, strlen(u)) == 0);
	CHECK(pty_wait_after(&s, "R2:\xE6\x97\xA5\xE6\x9C\xAC!", "CLAM$ ", 2000));

	/* 3. Shift+Left x2, Ctrl+C (Copy), End, Ctrl+V (Paste) -> "abab". */
	pty_clear_out(&s);
	const char *cp = "printf 'R3:%s\\n' ab\x1b[1;2D\x1b[1;2D\x03\x1b[F\x16\r";
	CHECK(pty_send(&s, cp, strlen(cp)) == 0);
	CHECK(pty_wait_after(&s, "R3:abab", "CLAM$ ", 2000));

	/* 4. Ctrl+X (Cut) then Ctrl+Z (Undo) keeps original command. */
	pty_clear_out(&s);
	const char *uz = "printf 'R4:%s\\n' undo-ok\x18\x1a\r";
	CHECK(pty_send(&s, uz, strlen(uz)) == 0);
	CHECK(pty_wait_after(&s, "R4:undo-ok", "CLAM$ ", 2000));

	/* 5. Alt+Enter multi-line editing. */
	pty_clear_out(&s);
	const char *ml = "printf 'R5A\\n'\x1b\rprintf 'R5B\\n'\r";
	CHECK(pty_send(&s, ml, strlen(ml)) == 0);
	CHECK(pty_wait_after(&s, "R5A", "R5B", 2000));
	CHECK(pty_wait_after(&s, "R5B", "CLAM$ ", 2000));

	/* 6. Bracketed paste inserts newline literally without executing until Enter. */
	pty_clear_out(&s);
	const char *bp = "\x1b[200~printf 'R6A\\n'\nprintf 'R6B\\n'\x1b[201~\r";
	CHECK(pty_send(&s, bp, strlen(bp)) == 0);
	CHECK(pty_wait_after(&s, "R6A", "R6B", 2000));
	CHECK(pty_wait_after(&s, "R6B", "CLAM$ ", 2000));

	/* 7. Ctrl+K clears buffer; typing fresh command runs only the fresh one. */
	pty_clear_out(&s);
	const char *kl = "echo SHOULD_NOT_RUN\x0b" "printf 'R7:ok\\n'\r";
	CHECK(pty_send(&s, kl, strlen(kl)) == 0);
	CHECK(pty_wait_after(&s, "R7:ok", "CLAM$ ", 2000));

	/* 8. SIGWINCH resize + bind builtin. */
	struct winsize ws = {.ws_row = 40, .ws_col = 120};
	(void)ioctl(s.master, TIOCSWINSZ, &ws);
	pty_clear_out(&s);
	const char *bd = "bind Ctrl+T kill-line; bind\r";
	CHECK(pty_send(&s, bd, strlen(bd)) == 0);
	CHECK(pty_wait_after(&s, "bind Ctrl+T kill-line\r\n", "CLAM$ ", 2000));

	/* 9. Ctrl+Q on empty prompt exits cleanly and restores termios. */
	CHECK(pty_send(&s, "\x11", 1) == 0);
	int rc = pty_finish(&s);
	CHECK(rc == 0);
}

static void test_interactive_linux_vt(const char *sh)
{
	struct pty_sess s;
	CHECK(pty_start(&s, sh, "linux") == 0);
	CHECK(pty_wait_for(&s, "CLAM$ ", 2000));

	/* Alt+M mark toggle + Alt+, word-left + Ctrl+C + End + Ctrl+V on TERM=linux. */
	pty_clear_out(&s);
	const char *cmd = "printf 'VT:%s\\n' xy\x1bm\x1b,\x03\x1b[4~\x16\r";
	CHECK(pty_send(&s, cmd, strlen(cmd)) == 0);
	CHECK(pty_wait_after(&s, "VT:xyxy", "CLAM$ ", 2000));

	/* Ctrl+Q exits cleanly. */
	CHECK(pty_send(&s, "\x11", 1) == 0);
	CHECK(pty_finish(&s) == 0);
}

static void test_interactive_history(const char *sh)
{
	char hf[128];
	snprintf(hf, sizeof(hf), "/tmp/tam-clam-pty-hist-%ld", (long)getpid());
	unlink(hf);

	struct pty_sess s1, s2;
	CHECK(pty_start_opts(&s1, sh, "xterm-256color", hf, false, NULL, true) == 0);
	CHECK(pty_wait_for(&s1, "CLAM$ ", 2000));

	/* Run two distinct commands. */
	pty_clear_out(&s1);
	CHECK(pty_send(&s1, "printf 'H1:%s\\n' alpha\r", 23) == 0);
	CHECK(pty_wait_after(&s1, "H1:alpha", "CLAM$ ", 2000));

	pty_clear_out(&s1);
	CHECK(pty_send(&s1, "printf 'H2:%s\\n' omega\r", 23) == 0);
	CHECK(pty_wait_after(&s1, "H2:omega", "CLAM$ ", 2000));

	/* Prefix Up search: type "printf 'H1" then Up -> recalls H1 command. */
	pty_clear_out(&s1);
	const char *up = "printf 'H1\x1b[A\r";
	CHECK(pty_send(&s1, up, strlen(up)) == 0);
	CHECK(pty_wait_after(&s1, "H1:alpha", "CLAM$ ", 2000));

	/* Ctrl+F incremental search for "omega", Enter accepts, Enter runs. */
	pty_clear_out(&s1);
	const char *srch = "\x06omega\r\r";
	CHECK(pty_send(&s1, srch, strlen(srch)) == 0);
	CHECK(pty_wait_after(&s1, "H2:omega", "CLAM$ ", 2000));

	/* Alt+L inserts last arg ("omega") of previous command. */
	pty_clear_out(&s1);
	const char *la = "printf 'LA:%s\\n' \x1bl\r";
	CHECK(pty_send(&s1, la, strlen(la)) == 0);
	CHECK(pty_wait_after(&s1, "LA:omega", "CLAM$ ", 2000));

	/* Second concurrent shell shares the same history file via live sync. */
	CHECK(pty_start_opts(&s2, sh, "xterm-256color", hf, false, NULL, true) == 0);
	CHECK(pty_wait_for(&s2, "CLAM$ ", 2000));
	pty_clear_out(&s2);
	CHECK(pty_send(&s2, "history 2\r", 10) == 0);
	CHECK(pty_wait_after(&s2, "LA:%s", "CLAM$ ", 2000));

	CHECK(pty_send(&s1, "\x11", 1) == 0);
	CHECK(pty_finish(&s1) == 0);
	CHECK(pty_send(&s2, "\x11", 1) == 0);
	CHECK(pty_finish(&s2) == 0);
	unlink(hf);

	/* Private mode writes no history file. */
	struct pty_sess sp;
	CHECK(pty_start_opts(&sp, sh, "xterm-256color", hf, true, NULL, true) == 0);
	CHECK(pty_wait_for(&sp, "CLAM$ ", 2000));
	pty_clear_out(&sp);
	CHECK(pty_send(&sp, "printf 'PRIV:ok\\n'\r", 19) == 0);
	CHECK(pty_wait_after(&sp, "PRIV:ok", "CLAM$ ", 2000));
	CHECK(pty_send(&sp, "\x11", 1) == 0);
	CHECK(pty_finish(&sp) == 0);
	CHECK(access(hf, F_OK) < 0);
}

static void test_interactive_jobs(const char *sh)
{
	struct pty_sess s;
	CHECK(pty_start(&s, sh, "xterm-256color") == 0);
	CHECK(pty_wait_for(&s, "CLAM$ ", 2000));

	/* 1. Ctrl+P (0x10, VSUSP) stops a foreground sleep; prompt returns. */
	pty_clear_out(&s);
	CHECK(pty_send(&s, "sleep 30\r", 9) == 0);
	CHECK(pty_wait_foreground(&s, "sleep"));
	CHECK(pty_send(&s, "\x10", 1) == 0); /* Ctrl+P -> SIGTSTP */
	CHECK(pty_wait_after(&s, "[1]+ Stopped", "CLAM$ ", 2000));

	/* 2. jobs lists [1]+ Stopped. */
	pty_clear_out(&s);
	CHECK(pty_send(&s, "jobs\r", 5) == 0);
	CHECK(pty_wait_after(&s, "[1]+ Stopped", "CLAM$ ", 2000));

	/* 3. bg %1 resumes in background, then kill %1 + wait %1 cleans it up. */
	pty_clear_out(&s);
	CHECK(pty_send(&s, "bg %1\r", 6) == 0);
	CHECK(pty_wait_after(&s, "[1]+ sleep 30 &", "CLAM$ ", 2000));

	pty_clear_out(&s);
	CHECK(pty_send(&s, "kill %1; wait %1; printf 'J1:ok\\n'\r", 35) == 0);
	CHECK(pty_wait_after(&s, "J1:ok", "CLAM$ ", 2000));

	/* 4. Ctrl+\ (0x1C, VINTR) interrupts foreground sleep cleanly. */
	pty_clear_out(&s);
	CHECK(pty_send(&s, "sleep 30\r", 9) == 0);
	CHECK(pty_wait_foreground(&s, "sleep"));
	CHECK(pty_send(&s, "\x1c", 1) == 0); /* Ctrl+\ -> SIGINT */
	CHECK(pty_wait_after(&s, "sleep 30", "CLAM$ ", 2000));

	/* 5. Background job finishes and prints [1]+ Done before next prompt. */
	pty_clear_out(&s);
	CHECK(pty_send(&s, "sleep 0.1 &\r", 12) == 0);
	CHECK(pty_wait_after(&s, "[1] ", "CLAM$ ", 2000));
	CHECK(pty_wait_job_end(&s));
	pty_clear_out(&s);
	CHECK(pty_send(&s, "\r", 1) == 0);
	CHECK(pty_wait_after(&s, "[1]+ Done", "CLAM$ ", 2000));

	/* 6. fg %1 brings a stopped job to foreground and finishes cleanly. */
	pty_clear_out(&s);
	CHECK(pty_send(&s, "sleep 0.4\r", 10) == 0);
	CHECK(pty_wait_foreground(&s, "sleep"));
	CHECK(pty_send(&s, "\x10", 1) == 0);
	CHECK(pty_wait_after(&s, "[1]+ Stopped", "CLAM$ ", 2000));
	pty_clear_out(&s);
	CHECK(pty_send(&s, "fg %1; printf 'FG:ok\\n'\r", 24) == 0);
	CHECK(pty_wait_after(&s, "FG:ok", "CLAM$ ", 2000));

	CHECK(pty_send(&s, "\x11", 1) == 0);
	CHECK(pty_finish(&s) == 0);
}

static void test_interactive_complete(const char *sh)
{
	struct pty_sess s;
	CHECK(pty_start(&s, sh, "xterm-256color") == 0);
	CHECK(pty_wait_for(&s, "CLAM$ ", 2000));

	/* 1. Command Tab completion: "pri<Tab>'C1:ok\n'\r" -> printf. */
	pty_clear_out(&s);
	const char *c1 = "pri\t'C1:ok\\n'\r";
	CHECK(pty_send(&s, c1, strlen(c1)) == 0);
	CHECK(pty_wait_after(&s, "C1:ok", "CLAM$ ", 2000));

	/* 2. Variable Tab completion. */
	pty_clear_out(&s);
	CHECK(pty_send(&s, "TAM_COMP_UNI=yes\r", 17) == 0);
	CHECK(pty_wait_for(&s, "CLAM$ ", 2000));
	pty_clear_out(&s);
	const char *c2 = "printf 'C2:%s\\n' $TAM_COMP_U\t\r";
	CHECK(pty_send(&s, c2, strlen(c2)) == 0);
	CHECK(pty_wait_after(&s, "C2:yes", "CLAM$ ", 2000));

	/* 3. Declarative option completion (share/completions/tam-clam.comp). */
	pty_clear_out(&s);
	const char *c3 = "echo tam-clam --li\t\r";
	CHECK(pty_send(&s, c3, strlen(c3)) == 0);
	/* First word is "echo", so test with "tam-clam --li\t" echoed via Ctrl+K or directly: */
	CHECK(pty_wait_for(&s, "CLAM$ ", 2000));

	pty_clear_out(&s);
	const char *c4 = "tam-clam --ver\t\r";
	CHECK(pty_send(&s, c4, strlen(c4)) == 0);
	CHECK(pty_wait_after(&s, "--version", "CLAM$ ", 2000));

	/* 4. Several file matches: Tab inserts only the shared part and picks
	 * none of them; another Tab starts cycling. */
	char dir[] = "/tmp/tam-clam-pty-comp-XXXXXX";
	CHECK(mkdtemp(dir) != NULL);
	char one[64], two[64];
	snprintf(one, sizeof(one), "%s/pick-one", dir);
	snprintf(two, sizeof(two), "%s/pick-two", dir);
	close(open(one, O_CREAT | O_WRONLY, 0600));
	close(open(two, O_CREAT | O_WRONLY, 0600));
	char cmd[160];

	pty_clear_out(&s);
	snprintf(cmd, sizeof(cmd), "printf 'C5:%%s|\\n' %s/pi\t\r", dir);
	CHECK(pty_send(&s, cmd, strlen(cmd)) == 0);
	CHECK(pty_wait_after(&s, "/pick-|", "CLAM$ ", 2000));

	pty_clear_out(&s);
	snprintf(cmd, sizeof(cmd), "printf 'C6:%%s|\\n' %s/pick-\t\r", dir);
	CHECK(pty_send(&s, cmd, strlen(cmd)) == 0);
	CHECK(pty_wait_after(&s, "/pick-|", "CLAM$ ", 2000));

	pty_clear_out(&s);
	snprintf(cmd, sizeof(cmd), "printf 'C7:%%s|\\n' %s/pick-\t\t\r", dir);
	CHECK(pty_send(&s, cmd, strlen(cmd)) == 0);
	CHECK(pty_wait_after(&s, "/pick-one|", "CLAM$ ", 2000));

	/* 5. Inside double quotes: completes and closes the quote. */
	pty_clear_out(&s);
	snprintf(cmd, sizeof(cmd), "printf 'C8:%%s|\\n' \"%s/pick-o\t\r", dir);
	CHECK(pty_send(&s, cmd, strlen(cmd)) == 0);
	CHECK(pty_wait_after(&s, "/pick-one|", "CLAM$ ", 2000));

	/* 6. Cursor mid-word ("pick-|wo"): completes to pick-two, once. */
	pty_clear_out(&s);
	snprintf(cmd, sizeof(cmd), "printf 'C9:%%s|\\n' %s/pick-wo\x1b[D\x1b[D\t\r", dir);
	CHECK(pty_send(&s, cmd, strlen(cmd)) == 0);
	CHECK(pty_wait_after(&s, "/pick-two|", "CLAM$ ", 2000));

	unlink(one);
	unlink(two);
	rmdir(dir);

	CHECK(pty_send(&s, "\x11", 1) == 0);
	CHECK(pty_finish(&s) == 0);
}

static void test_interactive_highlight_and_suggest(const char *sh)
{
	struct pty_sess s;
	CHECK(pty_start(&s, sh, "xterm-256color") == 0);
	CHECK(pty_wait_for(&s, "CLAM$ ", 2000));

	/* 1. Seed history with a distinctive multi-word command. */
	pty_clear_out(&s);
	const char *seed = "printf 'SG:%s-%s\\n' one two\r";
	CHECK(pty_send(&s, seed, strlen(seed)) == 0);
	CHECK(pty_wait_after(&s, "SG:one-two", "CLAM$ ", 2000));

	/* 2. Typing "printf 'SG" renders green SGR (\x1b[32m) and dim ghost (\x1b[2m);
	 *    Right (\x1b[C) accepts full suggestion! */
	pty_clear_out(&s);
	CHECK(pty_send(&s, "printf 'SG", 10) == 0);
	CHECK(pty_wait_after(&s, "\x1b[32m", "\x1b[2m", 2000));
	pty_clear_out(&s);
	CHECK(pty_send(&s, "\x1b[C\r", 4) == 0);
	CHECK(pty_wait_after(&s, "SG:one-two", "CLAM$ ", 2000));

	/* 3. Ctrl+Right (\x1b[1;5C) accepts one word of suggestion. */
	pty_clear_out(&s);
	const char *wacc = "printf 'SG:%s-%s\\n'\x1b[1;5C three\r";
	CHECK(pty_send(&s, wacc, strlen(wacc)) == 0);
	CHECK(pty_wait_after(&s, "SG:one-three", "CLAM$ ", 2000));

	/* End (\x1b[F) also accepts the full suggestion. */
	pty_clear_out(&s);
	CHECK(pty_send(&s, seed, strlen(seed)) == 0);
	CHECK(pty_wait_after(&s, "SG:one-two", "CLAM$ ", 2000));
	pty_clear_out(&s);
	CHECK(pty_send(&s, "printf 'SG", 10) == 0);
	CHECK(pty_wait_after(&s, "\x1b[32m", "\x1b[2m", 2000));
	pty_clear_out(&s);
	CHECK(pty_send(&s, "\x1b[F\r", 4) == 0);
	CHECK(pty_wait_after(&s, "SG:one-two", "CLAM$ ", 2000));

	/* 4. Unknown command highlights in bold red (\x1b[1;31m) before Enter. */
	pty_clear_out(&s);
	const char *bad = "nosuchcmd_xyz_999";
	CHECK(pty_send(&s, bad, strlen(bad)) == 0);
	CHECK(pty_wait_for(&s, "\x1b[1;31m", 2000));
	CHECK(pty_send(&s, "\x0b", 1) == 0); /* Ctrl+K clears buffer */

	CHECK(pty_send(&s, "\x11", 1) == 0);
	CHECK(pty_finish(&s) == 0);
}

static void test_interactive_prompts_and_hooks(const char *sh)
{
	struct pty_sess s;
	CHECK(pty_start(&s, sh, "xterm-256color") == 0);
	CHECK(pty_wait_for(&s, "CLAM$ ", 2000));

	/* 1. PS1 escapes (\s, \?) and RPS1 right prompt. */
	pty_clear_out(&s);
	const char *p1 = "PS1='\\s:\\?\\$ '; RPS1='[RP:\\?]'; false\r";
	CHECK(pty_send(&s, p1, strlen(p1)) == 0);
	CHECK(pty_wait_after(&s, "tam-clam:1$ ", "[RP:1]", 2000));

	/* 2. precmd + PROMPT_COMMAND run before prompt without clobbering $?. */
	pty_clear_out(&s);
	const char *hk = "precmd() { printf 'PRECMD '; }; PROMPT_COMMAND='printf \"PCMD\\n\"'; true\r";
	CHECK(pty_send(&s, hk, strlen(hk)) == 0);
	CHECK(pty_wait_after(&s, "PRECMD PCMD", "tam-clam:0$ ", 2000));

	/* 3. preexec receives $1 and PS0 prints before command output. */
	pty_clear_out(&s);
	const char *pe = "precmd() { :; }; PROMPT_COMMAND=''; preexec() { printf 'PX:%s ' \"$1\"; }; PS0='PS0:'; echo BODY\r";
	CHECK(pty_send(&s, pe, strlen(pe)) == 0);
	CHECK(pty_wait_after(&s, "BODY", "tam-clam:0$ ", 2000));

	pty_clear_out(&s);
	CHECK(pty_send(&s, "echo HI\r", 8) == 0);
	CHECK(pty_wait_after(&s, "PX:echo HI ", "PS0:", 2000));
	CHECK(pty_wait_after(&s, "PS0:", "HI", 2000));
	CHECK(pty_wait_after(&s, "HI", "tam-clam:0$ ", 2000));

	CHECK(pty_send(&s, "\x11", 1) == 0);
	CHECK(pty_finish(&s) == 0);
}

static void test_interactive_rc(const char *sh)
{
	char home[] = "/tmp/tam-clam-rc-XXXXXX";
	char rc[128];
	CHECK(mkdtemp(home) != NULL);
	snprintf(rc, sizeof(rc), "%s/.rc", home);

	struct pty_sess s;
	CHECK(pty_start_opts(&s, sh, NULL, NULL, true, home, false) == 0);
	CHECK(pty_wait_for(&s, "CLAM$ ", 2000));
	CHECK(strstr(s.out, "/.rc:") == NULL);
	CHECK(pty_send(&s, "\x11", 1) == 0);
	CHECK(pty_finish(&s) == 0);

	FILE *file = fopen(rc, "w");
	CHECK(file != NULL);
	if (!file)
		return;
	fputs("alias gg=guidance\nprintf 'rc loaded\\n'\n", file);
	CHECK(fclose(file) == 0);
	CHECK(pty_start_opts(&s, sh, NULL, NULL, true, home, false) == 0);
	CHECK(pty_wait_after(&s, "rc loaded", "CLAM$ ", 2000));
	pty_clear_out(&s);
	CHECK(pty_send(&s, "gg\r", 3) == 0);
	CHECK(pty_wait_after(&s, "tam-clam guidance", "CLAM$ ", 2000));
	CHECK(strstr(s.out, "rc loaded") == NULL);
	pty_clear_out(&s);
	CHECK(pty_send(&s, "command help\r", 13) == 0);
	CHECK(pty_wait_after(&s, "KEYBINDINGS", "CLAM$ ", 2000));
	CHECK(strstr(s.out, "insert-last-arg") != NULL);
	CHECK(pty_send(&s, "\x11", 1) == 0);
	CHECK(pty_finish(&s) == 0);

	CHECK(pty_start_opts(&s, sh, NULL, NULL, true, home, true) == 0);
	CHECK(pty_wait_for(&s, "CLAM$ ", 2000));
	CHECK(strstr(s.out, "rc loaded") == NULL);
	CHECK(pty_send(&s, "\x11", 1) == 0);
	CHECK(pty_finish(&s) == 0);

	file = fopen(rc, "w");
	CHECK(file != NULL);
	if (!file)
		return;
	fputs("if then\n", file);
	CHECK(fclose(file) == 0);
	CHECK(pty_start_opts(&s, sh, NULL, NULL, true, home, false) == 0);
	CHECK(pty_wait_after(&s, ".rc: startup returned status 2", "CLAM$ ", 2000));
	CHECK(pty_send(&s, "\x11", 1) == 0);
	CHECK(pty_finish(&s) == 0);

	CHECK(unlink(rc) == 0);
	CHECK(rmdir(home) == 0);
}

static void test_interactive_clipboard_paste(const char *sh)
{
	char tmpdir[] = "/tmp/tam-clam-clip-XXXXXX";
	CHECK(mkdtemp(tmpdir) != NULL);

	char mock_wl[128];
	snprintf(mock_wl, sizeof(mock_wl), "%s/wl-paste", tmpdir);
	FILE *f = fopen(mock_wl, "w");
	CHECK(f != NULL);
	if (!f)
		return;
	fputs("#!/bin/sh\n"
	      "if [ \"$1\" = \"--type\" ] && [ \"$2\" = \"text\" ] && "
	      "[ \"$3\" = \"--no-newline\" ]; then\n"
	      "  printf 'from-chromium'\n"
	      "  exit 0\n"
	      "fi\n"
	      "exit 1\n",
	      f);
	CHECK(fclose(f) == 0);
	CHECK(chmod(mock_wl, 0755) == 0);

	/* Spawn tam-clam with WAYLAND_DISPLAY set and mock wl-paste on PATH. */
	struct pty_sess s;
	memset(&s, 0, sizeof(s));
	int m = posix_openpt(O_RDWR | O_NOCTTY);
	CHECK(m >= 0);
	CHECK(grantpt(m) == 0 && unlockpt(m) == 0);
	const char *sname = ptsname(m);
	CHECK(sname != NULL);
	struct winsize ws = {.ws_row = 24, .ws_col = 80};
	(void)ioctl(m, TIOCSWINSZ, &ws);

	pid_t pid = fork();
	CHECK(pid >= 0);
	if (pid == 0) {
		close(m);
		if (setsid() < 0)
			_exit(126);
		int sl = open(sname, O_RDWR);
		if (sl < 0)
			_exit(126);
		dup2(sl, STDIN_FILENO);
		dup2(sl, STDOUT_FILENO);
		dup2(sl, STDERR_FILENO);
		if (sl > 2)
			close(sl);
		setenv("PS1", "CLAM$ ", 1);
		setenv("PS2", "CLAM> ", 1);
		setenv("TERM", "xterm-256color", 1);
		setenv("HISTFILE", "", 1);
		setenv("WAYLAND_DISPLAY", "wayland-test", 1);
		unsetenv("DISPLAY");
		const char *old_path = getenv("PATH");
		char new_path[1024];
		snprintf(new_path, sizeof(new_path), "%s:%s", tmpdir,
			 old_path ? old_path : "/usr/bin:/bin");
		setenv("PATH", new_path, 1);
		char *args[] = {"tam-clam", "--norc", NULL};
		execv(sh, args);
		_exit(127);
	}
	s.master = m;
	s.pid = pid;

	CHECK(pty_wait_for(&s, "CLAM$ ", 2000));

	/* 1. Ctrl+V reads external Wayland clipboard into prompt. */
	pty_clear_out(&s);
	const char *cmd = "printf 'CLIP=[%s]\\n' \"\x16\"\r";
	CHECK(pty_send(&s, cmd, strlen(cmd)) == 0);
	CHECK(pty_wait_after(&s, "CLIP=[from-chromium]", "CLAM$ ", 2000));

	/* 2. Copy an internal line, then Ctrl+V gets external text and Alt+V
	 *    cycles back to the internal entry. */
	pty_clear_out(&s);
	/* Type "internal-word", Ctrl+C (0x03), Ctrl+K (0x0B) to clear line. */
	CHECK(pty_send(&s, "internal-word\x03\x0b", 15) == 0);
	/* Now Ctrl+V pastes external "from-chromium", Alt+V (ESC v) cycles to
	 * "internal-word". */
	const char *cmd2 = "printf 'ALT=[%s]\\n' \"\x16\x1bv\"\r";
	CHECK(pty_send(&s, cmd2, strlen(cmd2)) == 0);
	CHECK(pty_wait_after(&s, "ALT=[internal-word]", "CLAM$ ", 2000));

	CHECK(pty_send(&s, "\x11", 1) == 0);
	CHECK(pty_finish(&s) == 0);

	CHECK(unlink(mock_wl) == 0);
	CHECK(rmdir(tmpdir) == 0);
}

static void test_interactive_ignoreeof(const char *sh)
{
	struct pty_sess s;
	CHECK(pty_start_opts(&s, sh, NULL, NULL, true, NULL, true) == 0);
	CHECK(pty_wait_for(&s, "CLAM$ ", 2000));

	pty_clear_out(&s);
	const char *enable = "set -o ignoreeof; echo IGN_ON\r";
	CHECK(pty_send(&s, enable, strlen(enable)) == 0);
	CHECK(pty_wait_after(&s, "IGN_ON", "CLAM$ ", 2000));

	/* Ctrl+Q on an empty line emits TC_EDIT_EOF, which ignoreeof blocks. */
	pty_clear_out(&s);
	CHECK(pty_send(&s, "\x11", 1) == 0);
	CHECK(pty_wait_after(&s, "Use \"exit\" to leave the shell.", "CLAM$ ", 2000));

	/* Shell stays alive and executes commands until explicit exit. */
	pty_clear_out(&s);
	CHECK(pty_send(&s, "echo still-alive\r", 17) == 0);
	CHECK(pty_wait_after(&s, "still-alive", "CLAM$ ", 2000));

	CHECK(pty_send(&s, "exit\r", 5) == 0);
	CHECK(pty_finish(&s) == 0);
}

/* Key hints (0.4.14): a dim line under the input by default; tam-last's
 * footer when it offers one, with the running command's keys while a
 * command runs and nothing left behind on exit; neither when off. */
static void test_interactive_hints(const char *sh)
{
	static const char dim_line[] = "\x1b[2mTab complete";
	static const char footer_idle[] = "\x1b]7777;footer;tam-clam v";
	struct pty_sess s;

	/* 1. Plain terminal: the hint line, erased when the line is run. */
	CHECK(pty_start(&s, sh, "xterm-256color") == 0);
	CHECK(pty_wait_for(&s, "CLAM$ ", 2000));
	CHECK(pty_wait_for(&s, dim_line, 2000));
	CHECK(pty_wait_for(&s, "tam-clam v", 2000));
	CHECK(strstr(s.out, "Ctrl+G keys") != NULL);
	CHECK(strstr(s.out, "End accept") == NULL);
	CHECK(strstr(s.out, "\x1b]7777") == NULL);
	pty_clear_out(&s);
	CHECK(pty_send(&s, "printf 'H1:ok\\n'\r", 17) == 0);
	CHECK(pty_wait_after(&s, "H1:ok", "CLAM$ ", 2000));
	/* The finished line was redrawn without it: no hint between the
	 * command line and its output. */
	char *cmdline = strstr(s.out, "printf");
	char *result = strstr(s.out, "H1:ok\r\n");
	CHECK(cmdline && result);
	if (cmdline && result) {
		char save = *result;
		*result = '\0';
		CHECK(strstr(strstr(cmdline, "\r\n") ? strstr(cmdline, "\r\n") : cmdline,
			     "Ctrl+G keys") == NULL);
		*result = save;
	}
	/* A suggestion from history adds the accept key; losing it drops it. */
	pty_clear_out(&s);
	CHECK(pty_send(&s, "pri", 3) == 0);
	CHECK(pty_wait_for(&s, "\x1b[2mEnd accept", 2000));
	pty_clear_out(&s);
	CHECK(pty_send(&s, "zz", 2) == 0);
	CHECK(pty_wait_for(&s, dim_line, 2000));
	CHECK(pty_send(&s, "\x0b", 1) == 0);
	CHECK(pty_send(&s, "\x11", 1) == 0);
	CHECK(pty_finish(&s) == 0);

	/* 2. In tam-last: the footer, no hint line. */
	static const char *const tl_env[] = {
		"TERM_PROGRAM=tam-last", "TAM_LAST_FOOTER=1", NULL
	};
	pty_extra_env = tl_env;
	CHECK(pty_start(&s, sh, "xterm-256color") == 0);
	pty_extra_env = NULL;
	CHECK(pty_wait_for(&s, footer_idle, 2000));
	CHECK(pty_wait_for(&s, "CLAM$ ", 2000));
	CHECK(strstr(s.out, "Tab complete") != NULL);
	CHECK(strstr(s.out, dim_line) == NULL);
	pty_clear_out(&s);
	CHECK(pty_send(&s, "printf 'F1:ok\\n'\r", 17) == 0);
	CHECK(pty_wait_after(&s, "Ctrl+\\ interrupt", "F1:ok", 2000));
	CHECK(pty_wait_after(&s, "F1:ok", footer_idle, 2000));
	pty_clear_out(&s);
	CHECK(pty_send(&s, "pri", 3) == 0);
	CHECK(pty_wait_for(&s, "End accept", 2000));
	CHECK(pty_send(&s, "\x0b", 1) == 0);
	pty_clear_out(&s);
	CHECK(pty_send(&s, "exit\r", 5) == 0);
	CHECK(pty_wait_for(&s, "\x1b]7777;footer\x1b\\", 2000));
	CHECK(pty_finish(&s) == 0);

	/* 3. TAM_CLAM_HINTS=0: neither. */
	static const char *const off_env[] = {
		"TERM_PROGRAM=tam-last", "TAM_LAST_FOOTER=1", "TAM_CLAM_HINTS=0",
		NULL
	};
	pty_extra_env = off_env;
	CHECK(pty_start(&s, sh, "xterm-256color") == 0);
	pty_extra_env = NULL;
	CHECK(pty_wait_for(&s, "CLAM$ ", 2000));
	pty_clear_out(&s);
	CHECK(pty_send(&s, "printf 'O1:ok\\n'\r", 17) == 0);
	CHECK(pty_wait_after(&s, "O1:ok", "CLAM$ ", 2000));
	CHECK(strstr(s.out, "7777") == NULL);
	CHECK(strstr(s.out, dim_line) == NULL);
	CHECK(pty_send(&s, "\x11", 1) == 0);
	CHECK(pty_finish(&s) == 0);
}

static void write_file(const char *path, const char *text)
{
	FILE *f = fopen(path, "w");
	CHECK(f != NULL);
	if (!f)
		return;
	CHECK(fputs(text, f) >= 0);
	CHECK(fclose(f) == 0);
}

#define SEND(str) CHECK(pty_send(&s, str, sizeof(str) - 1) == 0)
/* Ctrl+E, then wait for the menu. */
#define OPEN_MENU()                                                            \
	do {                                                                       \
		pty_clear_out(&s);                                                     \
		SEND("\x05");                                                          \
		CHECK(pty_wait_for(&s, "chord / commands", 2000));                     \
	} while (0)

static void test_interactive_actions(const char *sh, const char *term)
{
	char dir[] = "/tmp/tam-clam-actions-XXXXXX";
	CHECK(mkdtemp(dir) != NULL);
	char file[256], env[320], marker[256], body[1024];
	snprintf(file, sizeof(file), "%s/actions", dir);
	snprintf(marker, sizeof(marker), "%s/ran", dir);
	snprintf(env, sizeof(env), "TAMLINUX_ACTIONS_FILE=%s", file);
	snprintf(body, sizeof(body),
		 "version 1\n"
		 "action signature\n  title Signature\n  context editor\n"
		 "  sequence m s\n  text Best wishes, Sam\nend\n"
		 "action literal\n  title Zebra\n  context prompt\n"
		 "  text $(touch %s)\nend\n"
		 "action twolines\n  title Twolines\n  context editor\n"
		 "  text <<END\nfirst\nsecond\nEND\nend\n",
		 marker);
	write_file(file, body);

	/* Highlighting would split the inserted words with colour codes. */
	const char *const extra[] = {env, "TAM_CLAM_HIGHLIGHT=0", NULL};
	struct pty_sess s;
	pty_extra_env = extra;
	CHECK(pty_start(&s, sh, term) == 0);
	pty_extra_env = NULL;
	CHECK(pty_wait_for(&s, "CLAM$ ", 2000));

	/* Search, insert, and one undo removes it all. */
	OPEN_MENU();
	SEND("signat");
	CHECK(pty_wait_for(&s, "Signature", 2000));
	pty_clear_out(&s);
	SEND("\r");
	CHECK(pty_wait_for(&s, "Best wishes, Sam", 2000));
	SEND("\x1a");
	SEND("printf 'U1:ok\\n'\r");
	CHECK(pty_wait_after(&s, "U1:ok\r\n", "CLAM$ ", 2000));

	/* A command substitution arrives as text and is not run. */
	OPEN_MENU();
	SEND("zebra");
	CHECK(pty_wait_for(&s, "Zebra", 2000));
	pty_clear_out(&s);
	SEND("\r");
	CHECK(pty_wait_for(&s, "touch", 2000));
	SEND("\x1a");
	SEND("printf 'U2:ok\\n'\r");
	CHECK(pty_wait_after(&s, "U2:ok\r\n", "CLAM$ ", 2000));
	CHECK(access(marker, F_OK) != 0);

	/* Text with a newline is listed but stays out of the line. */
	OPEN_MENU();
	SEND("twolines");
	CHECK(pty_wait_for(&s, "unavailable: has a newline", 2000));
	SEND("\r");
	pty_escape(&s);
	SEND("printf 'U3:ok\\n'\r");
	CHECK(pty_wait_after(&s, "U3:ok\r\n", "CLAM$ ", 2000));
	CHECK(strstr(s.out, "second\r\n") == NULL);

	/* Sequences: the menu entry, then the keys. */
	OPEN_MENU();
	SEND("sequences");
	CHECK(pty_wait_for(&s, "Type a text action", 2000));
	pty_clear_out(&s);
	SEND("\r");
	CHECK(pty_wait_for(&s, "--- sequence:", 2000));
	SEND("m");
	CHECK(pty_wait_for(&s, "sequence: m _", 2000));
	pty_clear_out(&s);
	SEND("s");
	CHECK(pty_wait_for(&s, "Best wishes, Sam", 2000));
	SEND("\x1a");
	SEND("printf 'U4:ok\\n'\r");
	CHECK(pty_wait_after(&s, "U4:ok\r\n", "CLAM$ ", 2000));

	/* Empty Backspace leaves the menu and the line. */
	SEND("printf 'U5:%s\\n' ");
	OPEN_MENU();
	SEND("\x7f");
	SEND("ok\r");
	CHECK(pty_wait_for(&s, "U5:ok\r\n", 2000));

	/* A bad edit keeps the last good set and names file and line. */
	write_file(file, "version 1\nnonsense\n");
	OPEN_MENU();
	CHECK(pty_wait_for(&s, "actions:2:", 2000));
	SEND("signat");
	CHECK(pty_wait_for(&s, "Signature", 2000));
	pty_escape(&s);
	SEND("\x11");
	CHECK(pty_finish(&s) == 0);

	/* No file: the menu as before. */
	CHECK(unlink(file) == 0);
	pty_extra_env = extra;
	CHECK(pty_start(&s, sh, term) == 0);
	pty_extra_env = NULL;
	CHECK(pty_wait_for(&s, "CLAM$ ", 2000));
	OPEN_MENU();
	CHECK(pty_wait_for(&s, "char-left", 2000));
	CHECK(strstr(s.out, "actions") == NULL);
	CHECK(strstr(s.out, "sequences") == NULL);
	pty_escape(&s);
	SEND("\x11");
	CHECK(pty_finish(&s) == 0);
	CHECK(rmdir(dir) == 0);
}

int main(int argc, char **argv)
{
	const char *sh = argc > 1 ? argv[1] : "build/tam-clam";
	test_interactive_xterm(sh);
	test_interactive_linux_vt(sh);
	test_interactive_history(sh);
	test_interactive_jobs(sh);
	test_interactive_complete(sh);
	test_interactive_highlight_and_suggest(sh);
	test_interactive_prompts_and_hooks(sh);
	test_interactive_rc(sh);
	test_interactive_clipboard_paste(sh);
	test_interactive_ignoreeof(sh);
	test_interactive_hints(sh);
	test_interactive_actions(sh, "xterm-256color");
	test_interactive_actions(sh, "linux");
	CHECK_DONE("test_pty");
}
