/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Interactive line editor event loop, bracketed paste, overlays, $EDITOR,
 * termios management, and the `bind` builtin. */
#include <ctype.h>
#include <errno.h>
#include <fcntl.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

#include <tam.h>

#include "tam-clam/actions.h"
#include "tam-clam/builtins.h"
#include "tam-clam/complete.h"
#include "tam-clam/edit.h"
#include "tam-clam/hints.h"
#include "tam-clam/highlight.h"
#include "tam-clam/history.h"
#include "tam-clam/shell.h"
#include "tam-clam/signals.h"

int tc_editor_init(struct tc_editor *ed, int in_fd, int out_fd)
{
	memset(ed, 0, sizeof(*ed));
	ed->in_fd = in_fd;
	ed->out_fd = out_fd;
	const char *term = getenv("TERM");
	ed->is_linux_vt = (term != NULL && strcmp(term, "linux") == 0);
	tc_keymap_init_defaults(&ed->keymap);
	ed->actions = tc_actions_new();
	tc_clip_init(&ed->clip);
	if (isatty(in_fd) && tcgetattr(in_fd, &ed->orig_termios) == 0)
		ed->has_orig_termios = true;
	return 0;
}

void tc_editor_configure_child_termios(struct tc_editor *ed)
{
	if (!ed || !ed->has_orig_termios)
		return;
	struct termios t = ed->orig_termios;
	/* Per tam-idol/keys/keybindings.md & keys/keybindings.md:
	 *   VINTR = Ctrl+\ (0x1C), VQUIT disabled, VSUSP = Ctrl+P (0x10). */
	t.c_cc[VINTR] = 0x1C;
#ifdef _POSIX_VDISABLE
	t.c_cc[VQUIT] = _POSIX_VDISABLE;
#else
	t.c_cc[VQUIT] = 0;
#endif
	t.c_cc[VSUSP] = 0x10;
	(void)tcsetattr(ed->in_fd, TCSANOW, &t);
}

void tc_editor_restore_orig_termios(struct tc_editor *ed)
{
	if (!ed || !ed->has_orig_termios)
		return;
	(void)tcsetattr(ed->in_fd, TCSANOW, &ed->orig_termios);
}

void tc_editor_append_last_cmd(struct tc_editor *ed, const char *line, size_t len)
{
	if (!ed || !line)
		return;
	size_t add = (ed->last_cmd ? 1 : 0) + len;
	if (ed->last_cmd_len > TC_EDIT_BUF_MAX || add > TC_EDIT_BUF_MAX - ed->last_cmd_len)
		return;
	char *nb = realloc(ed->last_cmd, ed->last_cmd_len + add + 1);
	if (!nb)
		return;
	if (ed->last_cmd)
		nb[ed->last_cmd_len++] = '\n';
	if (len > 0)
		memcpy(nb + ed->last_cmd_len, line, len);
	ed->last_cmd_len += len;
	nb[ed->last_cmd_len] = '\0';
	ed->last_cmd = nb;
}

void tc_editor_clear_last_cmd(struct tc_editor *ed)
{
	if (!ed)
		return;
	free(ed->last_cmd);
	ed->last_cmd = NULL;
	ed->last_cmd_len = 0;
}

void tc_editor_finish(struct tc_editor *ed)
{
	if (!ed)
		return;
	tc_editor_restore_orig_termios(ed);
	tc_clip_finish(&ed->clip);
	tc_actions_free(ed->actions);
	tc_editor_clear_last_cmd(ed);
	memset(ed, 0, sizeof(*ed));
}

/* Lightweight lexical check: true if the buffer clearly needs another line
 * (unclosed quote, trailing backslash, or trailing pipe/and-or operator). */
static bool buffer_incomplete(const char *s, size_t len)
{
	bool in_sq = false, in_dq = false, esc = false;
	for (size_t i = 0; i < len; i++) {
		char c = s[i];
		if (esc) {
			esc = false;
			continue;
		}
		if (in_sq) {
			if (c == '\'')
				in_sq = false;
			continue;
		}
		if (in_dq) {
			if (c == '\\')
				esc = true;
			else if (c == '"')
				in_dq = false;
			continue;
		}
		if (c == '\\') {
			esc = true;
		} else if (c == '\'') {
			in_sq = true;
		} else if (c == '"') {
			in_dq = true;
		} else if (c == '#') {
			if (i == 0 || s[i - 1] == ' ' || s[i - 1] == '\t' ||
			    s[i - 1] == '\n' || s[i - 1] == ';') {
				while (i < len && s[i] != '\n')
					i++;
			}
		}
	}
	if (in_sq || in_dq || esc)
		return true;
	/* Trailing |, &&, || */
	size_t end = len;
	while (end > 0 && (s[end - 1] == ' ' || s[end - 1] == '\t'))
		end--;
	if (end > 0 && s[end - 1] == '|')
		return true;
	if (end >= 2 && s[end - 1] == '&' && s[end - 2] == '&')
		return true;
	return false;
}

#define GUIDANCE_KEYS \
	"Ctrl+X Cut   Ctrl+C Copy    Ctrl+V Paste (Alt+V prev)    Ctrl+Z Undo    Ctrl+Y Redo\n" \
	"Ctrl+A All   Ctrl+F History Ctrl+K Clear   Ctrl+L Redraw Ctrl+E Chord/Run Ctrl+Q Quit\n" \
	"Ctrl+Left/Right (Alt+,/.) Word   Ctrl+Home/End (Alt+</>) Buffer   Alt+M Mark\n" \
	"Alt+Enter Newline  Alt+E $EDITOR  Alt+L Last-arg  Tab Complete  Alt+# Comment"

static const char guidance_text[] =
	"--- Guide: editing a command (Ctrl+G or Escape closes) ---\n" GUIDANCE_KEYS;

int tc_bi_guidance(struct tc_shell *sh, int argc, char **argv, unsigned long line)
{
	(void)argv;
	if (argc != 1) {
		tc_error(sh, line, "usage: guidance");
		return TC_STATUS_USAGE;
	}
	static const char text[] =
		"tam-clam guidance\n" GUIDANCE_KEYS "\n\n"
		"Ctrl+G opens guidance in the line editor.\n"
		"command help shows the full guide and keybinding table.\n"
		"alias lists your shortcuts. history [N] lists recent commands.\n"
		"tam-clam --help shows command-line options.\n";
	return tc_write_all(STDOUT_FILENO, text, sizeof(text) - 1) < 0;
}

#undef GUIDANCE_KEYS

#ifndef TC_VERSION
#define TC_VERSION "unknown"
#endif

int tc_bi_help(struct tc_shell *sh, int argc, char **argv, unsigned long line)
{
	(void)argv;
	if (argc != 1) {
		tc_error(sh, line, "usage: help");
		return TC_STATUS_USAGE;
	}
	static const char text[] =
		"tam-clam " TC_VERSION " - the Tamlinux shell\n\n"
		"STARTING TAM-CLAM\n"
		"  tam-clam                 Interactive shell (sources ~/.rc if present)\n"
		"  tam-clam --norc          Interactive shell without ~/.rc\n"
		"  tam-clam --private       Do not read or write command history\n"
		"  tam-clam -c CMD [ARGS]   Run CMD string\n"
		"  tam-clam SCRIPT [ARGS]   Run script file (POSIX.1-2024 + extensions)\n"
		"  tam-clam --lint FILE...  Check scripts for syntax and lint warnings\n"
		"  tam-clam -v | --version  Print version\n"
		"  tam-clam --help          Print command-line usage\n\n"
		"INTERACTIVE FEATURES\n"
		"  ~/.rc            Sourced before the first interactive prompt; define aliases,\n"
		"                   abbreviations, functions, PS1, bind, and shopt here.\n"
		"  command help     Show this guide and the complete keybinding table.\n"
		"  guidance         Show a compact key summary (or press Ctrl+G at the prompt).\n"
		"  Key hints        A dim line under the prompt, or tam-last's footer row;\n"
		"                   TAM_CLAM_HINTS=0 in ~/.rc turns them off.\n"
		"  alias / unalias  Define or remove command aliases.\n"
		"  abbr             Manage fish-style abbreviations (expanded on Space/Enter).\n"
		"  history [N]      List recent commands (or the last N entries).\n"
		"  bind / unbind    Bind or unbind physical key chords to editor widgets.\n"
		"  jobs / fg / bg   List or resume background and paused jobs.\n"
		"  shopt            Toggle optional shell modes (e.g. globstar, strict modes).\n"
		"  tam-clam-gen-comp  Generate completions from man pages into XDG data dir.\n\n"
		"CLIPBOARD AND SIGNALS\n"
		"  Ctrl+C copies and Ctrl+Z undoes everywhere in Tamlinux (never signals).\n"
		"  Use Ctrl+\\ to interrupt a running command and Ctrl+P to pause it.\n\n"
		"KEYBINDINGS\n"
		"  Key                 Fallback        Widget                  Action\n"
		"  ------------------  --------------  ----------------------  ----------------------------------\n"
		"  Ctrl+A              -               select-all              Select entire command buffer\n"
		"  Ctrl+C              -               copy                    Copy selection or line (+ OSC 52)\n"
		"  Ctrl+E              -               execute                 Chord composer & widget menu\n"
		"  Ctrl+F              -               find                    Incremental history search\n"
		"  Ctrl+G              -               guidance                Show compact guidance overlay\n"
		"  Ctrl+K              -               kill-line               Clear current prompt buffer\n"
		"  Ctrl+L              -               clear-screen            Clear screen and redraw prompt\n"
		"  Ctrl+P              -               noop                    Pause foreground child (SIGTSTP)\n"
		"  Ctrl+Q              -               quit                    Exit tam-clam on empty prompt\n"
		"  Ctrl+V              -               paste                   Paste from clipboard\n"
		"  Ctrl+X              -               cut                     Cut selection or line (+ OSC 52)\n"
		"  Ctrl+Y              -               redo                    Redo last undone edit\n"
		"  Ctrl+Z              -               undo                    Undo last edit\n"
		"  Ctrl+\\              -               break                   Interrupt child (SIGINT) / clear\n"
		"  Left / Right        -               char-left / char-right  Move char (Right accepts hint)\n"
		"  Ctrl+Left / Right   Alt+, / Alt+.   word-left / word-right  Move word (Right accepts word)\n"
		"  Home / End          -               line-start / line-end   Move to start / end of line\n"
		"  Ctrl+Home / End     Alt+< / Alt+>   buffer-start / -end     Move to start / end of buffer\n"
		"  Up / Down           -               up-or-history-prev/next Move line or cycle history\n"
		"  Shift+Left / Right  Alt+M + arrows  select-char-left/right  Extend selection by character\n"
		"  Ctrl+Shift+L / R    Alt+M + Alt+,/. select-word-left/right  Extend selection by word\n"
		"  Shift+Home / End    Alt+M + Home/E  select-line-start/end   Extend selection to line edge\n";
	static const char keys[] =
		"  Alt+M               -               toggle-mark             Toggle keyboard selection mark\n"
		"  Backspace / Delete  -               delete-char-left/right  Delete char or active selection\n"
		"  Ctrl+Backspace      Alt+Backspace   delete-word-left        Delete word before cursor\n"
		"  Ctrl+Delete         Alt+D           delete-word-right       Delete word after cursor\n"
		"  Alt+K               -               delete-to-line-end      Delete to end of line\n"
		"  Alt+Shift+K         -               delete-to-line-start    Delete to start of line\n"
		"  Enter               -               accept-line             Submit command (or continue)\n"
		"  Alt+Enter           -               insert-newline          Insert literal newline\n"
		"  Escape              -               cancel-mode             Dismiss overlay, search, selection\n"
		"  Tab / Shift+Tab     -               complete-next / -prev   Complete / cycle completions\n"
		"  Alt+E               -               open-in-editor          Edit buffer in $VISUAL/$EDITOR\n"
		"  Alt+V               -               paste-prev              Cycle older clipboard entry\n"
		"  Alt+Q               -               insert-verbatim         Insert next key literally\n"
		"  Alt+#               -               comment-line            Comment buffer and submit\n"
		"  Alt+L               -               insert-last-arg         Insert last arg of prev command\n"
		"  Alt+N / Alt+Shift+N -               find-next / find-prev   Next / prev match in Ctrl+F\n\n"
		"  Reserved no-op Ctrl keys: Ctrl+B, Ctrl+D, Ctrl+N, Ctrl+O, Ctrl+R, Ctrl+S,\n"
		"  Ctrl+T, Ctrl+U, Ctrl+W.\n";
	return tc_write_all(STDOUT_FILENO, text, sizeof(text) - 1) < 0 ||
	       tc_write_all(STDOUT_FILENO, keys, sizeof(keys) - 1) < 0;
}

static unsigned next_chord_mods(unsigned mods)
{
	if (mods == 0)
		return TAM_MOD_CTRL;
	if (mods == TAM_MOD_CTRL)
		return TAM_MOD_ALT;
	if (mods == TAM_MOD_ALT)
		return TAM_MOD_SHIFT;
	if (mods == TAM_MOD_SHIFT)
		return TAM_MOD_CTRL | TAM_MOD_SHIFT;
	if (mods == (TAM_MOD_CTRL | TAM_MOD_SHIFT))
		return TAM_MOD_ALT | TAM_MOD_SHIFT;
	return 0;
}

static void format_chord_mods(unsigned mods, char *buf, size_t cap)
{
	size_t pos = 0;
	buf[0] = '\0';
	if (mods & TAM_MOD_CTRL)
		pos += (size_t)snprintf(buf + pos, cap - pos, "Ctrl+");
	if (mods & TAM_MOD_ALT)
		pos += (size_t)snprintf(buf + pos, cap - pos, "Alt+");
	if (mods & TAM_MOD_SHIFT)
		pos += (size_t)snprintf(buf + pos, cap - pos, "Shift+");
}

static bool tc_ci_strstr(const char *hay, const char *needle)
{
	if (!needle || !*needle)
		return true;
	if (!hay)
		return false;
	size_t nlen = strlen(needle);
	for (const char *p = hay; *p; p++) {
		size_t i = 0;
		while (i < nlen && p[i] &&
		       tolower((unsigned char)p[i]) == tolower((unsigned char)needle[i]))
			i++;
		if (i == nlen)
			return true;
	}
	return false;
}

/* Rows of the menu: widgets, then the "sequences" entry, then text actions.
 * Or, while stepping through a sequence, the entries still possible. */
#define TC_MENU_ACTIONS 256
#define TC_MENU_SHOW 8

struct menu_actions {
	const struct tc_actions *src;
	bool stepping;
	struct tam_action_key steps[TAM_ACTIONS_MAX_STEPS];
	size_t nsteps;
};

struct menu_choice {
	enum tc_widget widget;
	bool enter_sequences;
	const struct tam_action_entry *action;
};

static void menu_add(char *out, size_t cap, size_t *pos, const char *fmt, ...)
{
	if (*pos + 1 >= cap)
		return;
	va_list ap;
	va_start(ap, fmt);
	int w = vsnprintf(out + *pos, cap - *pos, fmt, ap);
	va_end(ap);
	if (w > 0)
		*pos += (size_t)w;
	if (*pos >= cap)
		*pos = cap - 1;
}

static void menu_add_action(char *out, size_t cap, size_t *pos,
			    const char *mark, const char *keys,
			    const struct tam_action_entry *e)
{
	char title[41];
	tc_actions_printable(e->title, title, sizeof(title));
	const char *why = tc_actions_blocked(e);
	menu_add(out, cap, pos, "\n%s%-14s %-22.22s %s%s%s%s", mark, keys, e->id,
		 title, why ? " (unavailable: " : "", why ? why : "",
		 why ? ")" : "");
}

static struct menu_choice build_sequence_overlay(const struct menu_actions *ma,
						 size_t *sel_io,
						 size_t *total_out, char *out,
						 size_t cap)
{
	struct menu_choice choice = {.widget = TC_W_NONE};
	const struct tam_action_entry *rows[TC_MENU_ACTIONS];
	size_t n = tc_actions_sequence(ma->src, ma->steps, ma->nsteps, rows,
				       TC_MENU_ACTIONS, NULL);
	size_t pos = 0;
	menu_add(out, cap, &pos, "--- sequence:");
	for (size_t i = 0; i < ma->nsteps; i++) {
		char key[64];
		if (tam_actions_format_key(&ma->steps[i], key, sizeof(key)) > 0)
			menu_add(out, cap, &pos, " %s", key);
	}
	menu_add(out, cap, &pos, " _ (type a key, Up/Down+Enter, Esc cancel) ---");
	if (total_out)
		*total_out = n;
	size_t sel = n > 0 ? *sel_io % n : 0;
	*sel_io = sel;
	if (n == 0)
		menu_add(out, cap, &pos,
			 "\n  (no sequence here; Backspace to go back)");
	size_t start = sel >= TC_MENU_SHOW ? sel - TC_MENU_SHOW + 1 : 0;
	for (size_t i = start; i < n && i < start + TC_MENU_SHOW; i++) {
		char keys[64];
		tc_actions_remaining(rows[i], ma->steps, ma->nsteps, keys,
				     sizeof(keys));
		menu_add_action(out, cap, &pos, i == sel ? "> " : "  ", keys,
				rows[i]);
	}
	if (n > 0)
		choice.action = rows[sel];
	return choice;
}

/* Build unified chord composer & filterable command menu overlay (Ctrl+E / chord-compose). */
static struct menu_choice build_palette_overlay(const struct tc_keymap *km,
					    const char *query,
					    unsigned chord_mods,
					    bool chord_has_key,
					    const tam_key_event_t *chord_key,
					    size_t *sel_io,
					    size_t *total_out,
					    char *out, size_t cap,
					    const struct menu_actions *ma)
{
	if (ma->stepping)
		return build_sequence_overlay(ma, sel_io, total_out, out, cap);
	struct menu_choice choice = {.widget = TC_W_NONE};
	size_t pos = 0;
	char chord_prefix[64] = {0};
	bool by_chord = (chord_mods != 0 || chord_has_key);

	if (chord_has_key && chord_key) {
		struct tc_key_seq seq = {.keys = {*chord_key}, .len = 1};
		if (tc_key_seq_format(&seq, chord_prefix, sizeof(chord_prefix)) < 0)
			format_chord_mods(chord_mods, chord_prefix, sizeof(chord_prefix));
		pos += (size_t)snprintf(out + pos, cap - pos,
					"--- chord composer: %s (Enter run, Tab mod, Esc cancel) ---",
					chord_prefix);
	} else if (chord_mods != 0) {
		format_chord_mods(chord_mods, chord_prefix, sizeof(chord_prefix));
		pos += (size_t)snprintf(out + pos, cap - pos,
					"--- chord composer: %s_ (press key, Tab mod, Esc cancel) ---",
					chord_prefix);
	} else {
		pos += (size_t)snprintf(out + pos, cap - pos,
					"--- chord / commands: %s_ (Tab mod, Up/Down+Enter run, Esc cancel) ---",
					query);
	}

	enum tc_widget matches[TC_W_COUNT];
	char match_keys[TC_W_COUNT][32];
	size_t nmatch = 0;

	for (size_t i = 0; i < tc_widget_count() && nmatch < TC_W_COUNT; i++) {
		const struct tc_widget_info *w = tc_widget_info_at(i);
		if (!w || w->id == TC_W_NOOP)
			continue;
		char kbuf[32] = {0};
		(void)tc_keymap_first_binding(km, w->id, kbuf, sizeof(kbuf));
		if (by_chord) {
			if (chord_has_key && chord_key) {
				enum tc_widget exact = TC_W_NONE;
				if (tc_keymap_lookup(km, chord_key, 1, &exact) == TC_MATCH_EXACT &&
				    exact == w->id) {
					matches[nmatch] = w->id;
					snprintf(match_keys[nmatch], sizeof(match_keys[nmatch]), "%s", kbuf);
					nmatch++;
				}
			} else if (kbuf[0] != '\0' &&
				   strncmp(kbuf, chord_prefix, strlen(chord_prefix)) == 0) {
				matches[nmatch] = w->id;
				snprintf(match_keys[nmatch], sizeof(match_keys[nmatch]), "%s", kbuf);
				nmatch++;
			}
		} else {
			if (query[0] != '\0' &&
			    !tc_ci_strstr(w->name, query) &&
			    !tc_ci_strstr(w->desc, query) &&
			    !tc_ci_strstr(kbuf, query))
				continue;
			matches[nmatch] = w->id;
			snprintf(match_keys[nmatch], sizeof(match_keys[nmatch]), "%s", kbuf);
			nmatch++;
		}
	}

	/* The chord composer lists bindings only; actions come with search. */
	const struct tam_action_entry *acts[TC_MENU_ACTIONS];
	size_t nact = 0;
	bool seq_row = false;
	if (!by_chord) {
		nact = tc_actions_search(ma->src, query, acts, TC_MENU_ACTIONS);
		seq_row = tc_actions_has_sequences(ma->src) &&
			  tc_ci_strstr("sequences", query);
	}
	size_t total = nmatch + (seq_row ? 1 : 0) + nact;

	if (total_out)
		*total_out = total;
	size_t sel = (sel_io && total > 0) ? (*sel_io % total) : 0;
	if (sel_io)
		*sel_io = sel;

	const char *err = tc_actions_error(ma->src);
	if (err)
		menu_add(out, cap, &pos, "\n  actions: %s", err);
	else if (nact > 0)
		menu_add(out, cap, &pos, "\n  actions from files %s",
			 tc_actions_hash(ma->src));

	if (total == 0) {
		menu_add(out, cap, &pos, "\n  (no matching command)");
		return choice;
	}

	size_t start = (sel >= TC_MENU_SHOW) ? (sel - TC_MENU_SHOW + 1) : 0;
	for (size_t i = start; i < total && i < start + TC_MENU_SHOW; i++) {
		const char *mark = (i == sel) ? "> " : "  ";
		if (i < nmatch) {
			const struct tc_widget_info *w =
				tc_widget_info_by_id(matches[i]);
			if (!w)
				continue;
			menu_add(out, cap, &pos, "\n%s%-14s %-22s %s", mark,
				 match_keys[i][0] ? match_keys[i] : "-",
				 w->name, w->desc);
		} else if (seq_row && i == nmatch) {
			menu_add(out, cap, &pos, "\n%s%-14s %-22s %s", mark, "-",
				 "sequences", "Type a text action's keys");
		} else {
			const struct tam_action_entry *a =
				acts[i - nmatch - (seq_row ? 1 : 0)];
			char keys[64];
			tc_actions_trigger_label(a, keys, sizeof(keys));
			menu_add_action(out, cap, &pos, mark, keys, a);
		}
	}
	if (sel < nmatch)
		choice.widget = matches[sel];
	else if (seq_row && sel == nmatch)
		choice.enter_sequences = true;
	else
		choice.action = acts[sel - nmatch - (seq_row ? 1 : 0)];
	return choice;
}

/* Open current buffer in $VISUAL or $EDITOR via a temp file. */
static int open_in_external_editor(struct tc_editor *ed, struct tc_shell *sh,
				   tam_tty_t *tty, struct tc_edit_buf *buf)
{
	const char *editor = NULL;
	if (sh) {
		editor = tc_var_get(&sh->vars, "VISUAL");
		if (!editor || !*editor)
			editor = tc_var_get(&sh->vars, "EDITOR");
	}
	if (!editor || !*editor)
		editor = "vi";

	/* A private, close-on-exec temporary file: in the user's runtime
	 * directory when there is one, else /tmp. */
	char path[4096];
	char *rdir = tam_runtime_dir("tam-clam");
	snprintf(path, sizeof(path), "%s/edit-XXXXXX", rdir ? rdir : "/tmp");
	free(rdir);
	int fd = mkstemp(path);
	if (fd < 0)
		return -1;
	(void)fcntl(fd, F_SETFD, FD_CLOEXEC);
	if (buf->len > 0 && tc_write_all(fd, buf->data, buf->len) < 0) {
		close(fd);
		unlink(path);
		return -1;
	}
	close(fd);

	/* Restore normal terminal mode while the external editor runs. */
	tam_tty_paste(tty, false);
	tam_tty_raw(tty, false);
	tc_editor_restore_orig_termios(ed);

	/* The shell ignores Ctrl+C and Ctrl+\ until the editor ends. */
	const char *argv[] = { editor, path, NULL };
	int code = -1;
	int ran = tam_run_foreground(argv, &code);

	tc_editor_configure_child_termios(ed);
	(void)tam_tty_raw(tty, true);
	(void)tam_tty_paste(tty, true);

	if (ran == 0 && code == 0) {
		size_t total = 0;
		char *text = tam_fs_read(path, TC_EDIT_BUF_MAX, &total);
		if (text) {
			while (total > 0 && (text[total - 1] == '\n' || text[total - 1] == '\r'))
				total--;
			(void)tc_ebuf_set(buf, text, total);
			free(text);
		}
	}
	unlink(path);
	return 0;
}

/* Read text from the Wayland (wl-paste) or X11 (xclip) system clipboard.
 * Returns true with a newly allocated, NUL-terminated buffer on success. */
static bool read_system_clipboard(bool is_linux_vt, char **out_buf,
				  size_t *out_len)
{
	if (is_linux_vt || !out_buf || !out_len)
		return false;
	*out_buf = NULL;
	*out_len = 0;

	const char *const wl_argv[] = {"wl-paste", "--type", "text",
				       "--no-newline", NULL};
	const char *const x_argv[] = {"xclip", "-out", "-selection",
				      "clipboard", NULL};
	const char *const *argv = NULL;

	const char *wl = getenv("WAYLAND_DISPLAY");
	const char *x11 = getenv("DISPLAY");
	if (wl && *wl)
		argv = wl_argv;
	else if (x11 && *x11)
		argv = x_argv;
	else
		return false;

	tam_exec_opts_t opts = {
		.timeout_ms = 300,
		.max_output = TC_EDIT_BUF_MAX,
	};
	tam_exec_result_t res = tam_exec_opts(argv, &opts);
	if (res.exit_code != 0 || res.timed_out || !res.stdout_buf ||
	    res.stdout_len == 0) {
		tam_exec_result_free(&res);
		return false;
	}

	char *clean = malloc(res.stdout_len + 1);
	if (!clean) {
		tam_exec_result_free(&res);
		return false;
	}
	size_t w = 0;
	for (size_t i = 0; i < res.stdout_len; i++) {
		char c = res.stdout_buf[i];
		if (c == '\0')
			continue;
		if (c == '\r') {
			clean[w++] = '\n';
			if (i + 1 < res.stdout_len &&
			    res.stdout_buf[i + 1] == '\n')
				i++;
		} else {
			clean[w++] = c;
		}
	}
	clean[w] = '\0';
	tam_exec_result_free(&res);

	if (w == 0) {
		free(clean);
		return false;
	}
	*out_buf = clean;
	*out_len = w;
	return true;
}

/* Insert a piece of a bracketed paste (tam_key's TAM_KEY_PASTE events),
 * turning carriage returns into newlines. */
static bool paste_insert(struct tc_edit_buf *buf, const char *text, size_t len)
{
	bool changed = false;
	for (size_t i = 0; i < len; i++) {
		char c = text[i] == '\r' ? '\n' : text[i];
		if (tc_ebuf_insert(buf, &c, 1, false) == 0)
			changed = true;
	}
	return changed;
}

enum overlay_mode {
	OV_NONE = 0,
	OV_GUIDANCE,
	OV_PALETTE,
	OV_SEARCH,
	OV_COMPLETE,
};

struct edit_ctx {
	struct tc_editor *ed;
	struct tc_shell *sh;
	tam_tty_t *tty;
	struct tc_edit_buf *buf;
	struct tc_render_state *rs;
	enum overlay_mode ov_mode;
	bool verbatim_next;
	bool done;
	enum tc_edit_status status;
	/* Up/Down prefix history browsing state. */
	bool hist_browsing;
	ssize_t hist_idx;
	char *hist_draft;
	size_t hist_draft_len;
	size_t hist_prefix_len;
	/* Alt+L insert-last-arg cycling state. */
	bool last_arg_active;
	size_t last_arg_start;
	size_t last_arg_end;
	ssize_t last_arg_idx;
	/* Ctrl+F incremental search saved buffer. */
	char *srch_saved;
	size_t srch_saved_len;
	ssize_t srch_idx;
	/* Tab/Shift+Tab completion cycling state. */
	struct tc_comp_list comp;
	bool comp_active;
	ssize_t comp_idx;
	size_t comp_span_end;
	char *comp_orig;
	size_t comp_orig_len;
	/* Text actions in the Ctrl+E menu. */
	struct menu_actions menu;
	/* Active history suggestion suffix (0.2.4). */
	bool want_sg;
	const char *ghost;
};

static void ctx_reset_comp(struct edit_ctx *ctx, bool restore)
{
	if (restore && ctx->comp_active && ctx->comp_orig) {
		if (ctx->comp_span_end <= ctx->buf->len &&
		    ctx->comp.tok_start <= ctx->comp_span_end) {
			(void)tc_ebuf_delete_range(ctx->buf, ctx->comp.tok_start,
						   ctx->comp_span_end, true);
			(void)tc_ebuf_insert(ctx->buf, ctx->comp_orig,
					     ctx->comp_orig_len, false);
		}
	}
	tc_comp_list_finish(&ctx->comp);
	free(ctx->comp_orig);
	ctx->comp_orig = NULL;
	ctx->comp_orig_len = 0;
	ctx->comp_active = false;
	ctx->comp_idx = -1;
	ctx->comp_span_end = 0;
	if (ctx->ov_mode == OV_COMPLETE)
		ctx->ov_mode = OV_NONE;
}

static void build_comp_overlay(const struct edit_ctx *ctx, char *out, size_t cap)
{
	if (!ctx->comp_active || ctx->comp.count == 0) {
		out[0] = '\0';
		return;
	}
	size_t pos = 0;
	pos += (size_t)snprintf(out + pos, cap - pos,
				"--- completions (%s%zu; Tab/Shift+Tab cycle, Esc cancel) ---",
				ctx->comp.truncated ? "first " : "",
				ctx->comp.count);
	size_t max_show = 8;
	size_t start = 0;
	if (ctx->comp_idx >= 0 && (size_t)ctx->comp_idx >= max_show)
		start = (size_t)ctx->comp_idx - max_show + 1;
	for (size_t i = start; i < ctx->comp.count && i < start + max_show; i++) {
		const struct tc_comp_item *it = &ctx->comp.items[i];
		const char *mark = ((ssize_t)i == ctx->comp_idx) ? "> " : "  ";
		if (it->desc) {
			pos += (size_t)snprintf(out + pos, cap - pos, "\n%s%-22s %s",
						mark, it->text, it->desc);
		} else {
			pos += (size_t)snprintf(out + pos, cap - pos, "\n%s%s",
						mark, it->text);
		}
		if (pos + 4 >= cap)
			break;
	}
}

static void apply_comp_choice(struct edit_ctx *ctx, const char *rep, size_t rlen,
			      bool add_space)
{
	struct tc_edit_buf *b = ctx->buf;
	if (ctx->comp_span_end > b->len || ctx->comp.tok_start > ctx->comp_span_end)
		return;
	(void)tc_ebuf_delete_range(b, ctx->comp.tok_start, ctx->comp_span_end, true);
	(void)tc_ebuf_insert(b, rep, rlen, false);
	if (add_space)
		(void)tc_ebuf_insert(b, " ", 1, false);
	ctx->comp_span_end = b->cursor;
}

/* Show item it in place of the word while cycling: closed, so Enter runs a
 * complete line, but with no space. */
static void apply_comp_item(struct edit_ctx *ctx, const struct tc_comp_item *it)
{
	size_t tl = strlen(it->text);
	char *rep = malloc(tl + 2);
	if (!rep)
		return;
	memcpy(rep, it->text, tl);
	if (it->close)
		rep[tl++] = it->close;
	apply_comp_choice(ctx, rep, tl, false);
	free(rep);
}

/* Accept the only match: insert it, step over the rest of the word when the
 * match already ends with it, then close any quote and add a space. */
static void accept_comp_item(struct edit_ctx *ctx, const struct tc_comp_item *it)
{
	struct tc_edit_buf *b = ctx->buf;
	apply_comp_choice(ctx, it->text, strlen(it->text), false);
	if (ctx->comp.suffix_len > 0 &&
	    b->cursor + ctx->comp.suffix_len <= b->len)
		tc_ebuf_move(b, b->cursor + ctx->comp.suffix_len, false);
	if (it->close)
		(void)tc_ebuf_insert(b, &it->close, 1, false);
	if (it->append_sp && (b->cursor == b->len || b->data[b->cursor] != ' '))
		(void)tc_ebuf_insert(b, " ", 1, false);
}

static void run_complete(struct edit_ctx *ctx, int step)
{
	if (!ctx->sh)
		return;
	struct tc_edit_buf *b = ctx->buf;

	if (!ctx->comp_active) {
		if (tc_complete(ctx->sh, b->data ? b->data : "", b->len,
				b->cursor, &ctx->comp) < 0 ||
		    ctx->comp.count == 0) {
			tc_comp_list_finish(&ctx->comp);
			return;
		}
		size_t olen = ctx->comp.tok_end - ctx->comp.tok_start;
		ctx->comp_orig = malloc(olen + 1);
		if (!ctx->comp_orig) {
			tc_comp_list_finish(&ctx->comp);
			return;
		}
		if (olen > 0)
			memcpy(ctx->comp_orig, b->data + ctx->comp.tok_start, olen);
		ctx->comp_orig[olen] = '\0';
		ctx->comp_orig_len = olen;
		ctx->comp_span_end = ctx->comp.tok_end;
		ctx->comp_active = true;

		if (ctx->comp.count == 1) {
			accept_comp_item(ctx, &ctx->comp.items[0]);
			ctx_reset_comp(ctx, false);
			return;
		}

		/* Several matches: insert only what they all share, list them,
		 * and pick none. A further Tab or Shift+Tab starts cycling. */
		size_t lcp = tc_comp_common_prefix(&ctx->comp);
		if (lcp > olen)
			apply_comp_choice(ctx, ctx->comp.items[0].text, lcp, false);
		ctx->comp_idx = -1;
		ctx->ov_mode = OV_COMPLETE;
		return;
	}

	if (ctx->comp_idx < 0) {
		ctx->comp_idx = (step > 0) ? 0 : (ssize_t)ctx->comp.count - 1;
	} else {
		ssize_t n = (ssize_t)ctx->comp.count;
		ctx->comp_idx = (ctx->comp_idx + step + n) % n;
	}
	apply_comp_item(ctx, &ctx->comp.items[ctx->comp_idx]);
	ctx->ov_mode = OV_COMPLETE;
}

static void ctx_reset_hist_browse(struct edit_ctx *ctx)
{
	ctx->hist_browsing = false;
	ctx->hist_idx = -1;
	free(ctx->hist_draft);
	ctx->hist_draft = NULL;
	ctx->hist_draft_len = 0;
	ctx->hist_prefix_len = 0;
}

static void ctx_reset_last_arg(struct edit_ctx *ctx)
{
	ctx->last_arg_active = false;
	ctx->last_arg_idx = -1;
}

static void ctx_free_search_saved(struct edit_ctx *ctx)
{
	free(ctx->srch_saved);
	ctx->srch_saved = NULL;
	ctx->srch_saved_len = 0;
	ctx->srch_idx = -1;
}

static void build_search_overlay(struct edit_ctx *ctx, const char *query,
				 char *out, size_t cap)
{
	struct tc_history *h = ctx->sh ? ctx->sh->hist : NULL;
	const char *match = NULL;
	if (h && ctx->srch_idx >= 0 && (size_t)ctx->srch_idx < h->count)
		match = h->entries[ctx->srch_idx].cmd;
	if (match) {
		(void)snprintf(out, cap,
			       "--- history search: %s_ (Enter accept, Ctrl+F/Alt+N next, Alt+Shift+N prev, Esc cancel) ---",
			       query);
	} else {
		(void)snprintf(out, cap,
			       "--- history search: %s_ (no match; Esc cancel) ---",
			       query);
	}
}

static void search_apply(struct edit_ctx *ctx, const char *query, ssize_t start_idx, int step)
{
	struct tc_history *h = ctx->sh ? ctx->sh->hist : NULL;
	if (!h || h->count == 0) {
		ctx->srch_idx = -1;
		return;
	}
	ssize_t idx = tc_hist_find_substr(h, query, start_idx, step);
	if (idx >= 0) {
		ctx->srch_idx = idx;
		const struct tc_hist_entry *e = &h->entries[idx];
		(void)tc_ebuf_set(ctx->buf, e->cmd, e->cmd_len);
	} else if (start_idx == (ssize_t)h->count - 1 && step == -1) {
		ctx->srch_idx = -1;
	}
}

static void hist_step(struct edit_ctx *ctx, int step)
{
	struct tc_history *h = ctx->sh ? ctx->sh->hist : NULL;
	if (!h)
		return;
	if (!ctx->hist_browsing) {
		if (step > 0)
			return;
		(void)tc_hist_sync(h);
		if (h->count == 0)
			return;
		ctx->hist_draft = malloc(ctx->buf->len + 1);
		if (!ctx->hist_draft)
			return;
		if (ctx->buf->len > 0)
			memcpy(ctx->hist_draft, ctx->buf->data, ctx->buf->len);
		ctx->hist_draft[ctx->buf->len] = '\0';
		ctx->hist_draft_len = ctx->buf->len;
		ctx->hist_prefix_len = ctx->buf->cursor;
		ssize_t idx = tc_hist_find_prefix(h, ctx->hist_draft,
						  ctx->hist_prefix_len,
						  (ssize_t)h->count - 1, -1);
		if (idx < 0) {
			ctx_reset_hist_browse(ctx);
			return;
		}
		ctx->hist_browsing = true;
		ctx->hist_idx = idx;
		(void)tc_ebuf_set(ctx->buf, h->entries[idx].cmd, h->entries[idx].cmd_len);
		return;
	}

	ssize_t next_start = ctx->hist_idx + step;
	if (step > 0 && (next_start >= (ssize_t)h->count)) {
		(void)tc_ebuf_set(ctx->buf, ctx->hist_draft, ctx->hist_draft_len);
		ctx->buf->cursor = ctx->hist_prefix_len <= ctx->buf->len ?
				   ctx->hist_prefix_len : ctx->buf->len;
		ctx_reset_hist_browse(ctx);
		return;
	}
	ssize_t idx = tc_hist_find_prefix(h, ctx->hist_draft,
					  ctx->hist_prefix_len, next_start, step);
	if (idx >= 0) {
		ctx->hist_idx = idx;
		(void)tc_ebuf_set(ctx->buf, h->entries[idx].cmd, h->entries[idx].cmd_len);
	} else if (step > 0) {
		(void)tc_ebuf_set(ctx->buf, ctx->hist_draft, ctx->hist_draft_len);
		ctx->buf->cursor = ctx->hist_prefix_len <= ctx->buf->len ?
				   ctx->hist_prefix_len : ctx->buf->len;
		ctx_reset_hist_browse(ctx);
	}
}

static void insert_last_arg(struct edit_ctx *ctx)
{
	struct tc_history *h = ctx->sh ? ctx->sh->hist : NULL;
	if (!h)
		return;
	if (!ctx->last_arg_active) {
		(void)tc_hist_sync(h);
		if (h->count == 0)
			return;
		ctx->last_arg_idx = (ssize_t)h->count - 1;
	} else {
		if (ctx->last_arg_idx <= 0)
			return;
		ctx->last_arg_idx--;
	}

	while (ctx->last_arg_idx >= 0) {
		const struct tc_hist_entry *e = &h->entries[ctx->last_arg_idx];
		size_t wlen = 0;
		char *word = tc_hist_last_arg(e->cmd, e->cmd_len, &wlen);
		if (word && wlen > 0) {
			if (ctx->last_arg_active &&
			    ctx->last_arg_end <= ctx->buf->len &&
			    ctx->last_arg_start <= ctx->last_arg_end) {
				(void)tc_ebuf_delete_range(ctx->buf, ctx->last_arg_start,
							   ctx->last_arg_end, true);
			}
			size_t s0 = 0, s1 = 0;
			size_t start = tc_ebuf_sel_range(ctx->buf, &s0, &s1) ?
				       s0 : ctx->buf->cursor;
			if (tc_ebuf_insert(ctx->buf, word, wlen, true) == 0) {
				ctx->last_arg_active = true;
				ctx->last_arg_start = start;
				ctx->last_arg_end = start + wlen;
			}
			free(word);
			return;
		}
		free(word);
		ctx->last_arg_idx--;
	}
}

/* Put an action's text at the cursor as one undo step. It is only edited
 * text: nothing is run or submitted. */
static void insert_action(struct edit_ctx *ctx,
			  const struct tam_action_entry *a)
{
	ctx_reset_hist_browse(ctx);
	ctx_reset_last_arg(ctx);
	ctx_reset_comp(ctx, false);
	(void)tc_ebuf_insert(ctx->buf, a->text, a->text_len, true);
}

/* A key press while stepping through a sequence. */
static void sequence_key(struct edit_ctx *ctx, const tam_key_event_t *ev,
			 size_t *sel)
{
	struct menu_actions *ma = &ctx->menu;
	struct tam_action_key step;
	if (ma->nsteps >= TAM_ACTIONS_MAX_STEPS || !tc_actions_step(ev, &step))
		return;
	ma->steps[ma->nsteps++] = step;
	*sel = 0;
	const struct tam_action_entry *rows[2];
	bool complete = false;
	(void)tc_actions_sequence(ma->src, ma->steps, ma->nsteps, rows, 2,
				  &complete);
	if (complete && !tc_actions_blocked(rows[0])) {
		insert_action(ctx, rows[0]);
		ctx->ov_mode = OV_NONE;
	}
}

/* Insert the rest of the history suggestion when the cursor is at the end
 * of the buffer. Returns false when there is nothing to accept. */
static bool accept_suggestion(struct edit_ctx *ctx)
{
	struct tc_edit_buf *b = ctx->buf;
	if (!ctx->want_sg || b->has_mark || b->cursor != b->len || b->len == 0)
		return false;
	const char *g = tc_suggest_history(ctx->sh, b->data, b->len);
	if (!g || !g[0])
		return false;
	const char *nl = strchr(g, '\n');
	size_t glen = nl ? (size_t)(nl - g) : strlen(g);
	(void)tc_ebuf_insert(b, g, glen, true);
	ctx->ghost = NULL;
	return true;
}

static void dispatch_widget(struct edit_ctx *ctx, enum tc_widget w)
{
	struct tc_edit_buf *b = ctx->buf;
	struct tc_clip_ring *clip = &ctx->ed->clip;

	if (w != TC_W_UP_OR_HIST && w != TC_W_DOWN_OR_HIST)
		ctx_reset_hist_browse(ctx);
	if (w != TC_W_INSERT_LAST_ARG)
		ctx_reset_last_arg(ctx);
	if (w != TC_W_COMPLETE_NEXT && w != TC_W_COMPLETE_PREV && w != TC_W_CANCEL_MODE)
		ctx_reset_comp(ctx, false);

	switch (w) {
	case TC_W_CHAR_LEFT:
		tc_ebuf_move(b, tc_ebuf_prev_cluster(b, b->cursor), b->has_mark);
		break;
	case TC_W_CHAR_RIGHT:
		if (accept_suggestion(ctx))
			break;
		tc_ebuf_move(b, tc_ebuf_next_cluster(b, b->cursor), b->has_mark);
		break;
	case TC_W_WORD_LEFT:
		tc_ebuf_move(b, tc_ebuf_word_left_pos(b, b->cursor), b->has_mark);
		break;
	case TC_W_WORD_RIGHT:
		if (ctx->want_sg && !b->has_mark && b->cursor == b->len && b->len > 0) {
			const char *g = tc_suggest_history(ctx->sh, b->data, b->len);
			if (g && g[0]) {
				size_t n = 0;
				while (g[n] == ' ' || g[n] == '\t')
					n++;
				while (g[n] && g[n] != ' ' && g[n] != '\t' && g[n] != '\n')
					n++;
				if (n > 0) {
					(void)tc_ebuf_insert(b, g, n, true);
					break;
				}
			}
		}
		tc_ebuf_move(b, tc_ebuf_word_right_pos(b, b->cursor), b->has_mark);
		break;
	case TC_W_LINE_START:
		tc_ebuf_move(b, tc_ebuf_line_start_pos(b, b->cursor), b->has_mark);
		break;
	case TC_W_LINE_END:
		if (accept_suggestion(ctx))
			break;
		tc_ebuf_move(b, tc_ebuf_line_end_pos(b, b->cursor), b->has_mark);
		break;
	case TC_W_BUFFER_START:
		tc_ebuf_move(b, 0, b->has_mark);
		break;
	case TC_W_BUFFER_END:
		tc_ebuf_move(b, b->len, b->has_mark);
		break;
	case TC_W_UP_OR_HIST:
		if (ctx->hist_browsing || !tc_ebuf_move_line_up(b, b->has_mark))
			hist_step(ctx, -1);
		break;
	case TC_W_DOWN_OR_HIST:
		if (ctx->hist_browsing || !tc_ebuf_move_line_down(b, b->has_mark))
			hist_step(ctx, 1);
		break;
	case TC_W_SEL_CHAR_LEFT:
		tc_ebuf_move(b, tc_ebuf_prev_cluster(b, b->cursor), true);
		break;
	case TC_W_SEL_CHAR_RIGHT:
		tc_ebuf_move(b, tc_ebuf_next_cluster(b, b->cursor), true);
		break;
	case TC_W_SEL_WORD_LEFT:
		tc_ebuf_move(b, tc_ebuf_word_left_pos(b, b->cursor), true);
		break;
	case TC_W_SEL_WORD_RIGHT:
		tc_ebuf_move(b, tc_ebuf_word_right_pos(b, b->cursor), true);
		break;
	case TC_W_SEL_LINE_START:
		tc_ebuf_move(b, tc_ebuf_line_start_pos(b, b->cursor), true);
		break;
	case TC_W_SEL_LINE_END:
		tc_ebuf_move(b, tc_ebuf_line_end_pos(b, b->cursor), true);
		break;
	case TC_W_SEL_ALL:
		tc_ebuf_select_all(b);
		break;
	case TC_W_TOGGLE_MARK:
		tc_ebuf_toggle_mark(b);
		break;
	case TC_W_COPY: {
		const char *txt = NULL;
		size_t tlen = 0;
		if (tc_ebuf_copy(b, clip, &txt, &tlen) == 0 && txt && tlen > 0)
			(void)tc_render_osc52(ctx->tty, ctx->ed->is_linux_vt, txt, tlen);
		break;
	}
	case TC_W_CUT: {
		const char *txt = NULL;
		size_t tlen = 0;
		if (tc_ebuf_cut(b, clip, &txt, &tlen) == 0 && txt && tlen > 0)
			(void)tc_render_osc52(ctx->tty, ctx->ed->is_linux_vt, txt, tlen);
		break;
	}
	case TC_W_PASTE: {
		char *ext = NULL;
		size_t ext_len = 0;
		if (read_system_clipboard(ctx->ed->is_linux_vt, &ext, &ext_len)) {
			size_t top_len = 0;
			const char *top = tc_clip_get(clip, 0, &top_len);
			if (!top || top_len != ext_len ||
			    memcmp(top, ext, ext_len) != 0)
				(void)tc_clip_push(clip, ext, ext_len);
			free(ext);
		}
		(void)tc_ebuf_paste(b, clip);
		break;
	}
	case TC_W_PASTE_PREV:
		(void)tc_ebuf_paste_prev(b, clip);
		break;
	case TC_W_UNDO:
		(void)tc_ebuf_undo(b);
		break;
	case TC_W_REDO:
		(void)tc_ebuf_redo(b);
		break;
	case TC_W_DEL_CHAR_LEFT:
		(void)tc_ebuf_delete_char_left(b);
		break;
	case TC_W_DEL_CHAR_RIGHT:
		(void)tc_ebuf_delete_char_right(b);
		break;
	case TC_W_DEL_WORD_LEFT:
		(void)tc_ebuf_delete_word_left(b, clip);
		break;
	case TC_W_DEL_WORD_RIGHT:
		(void)tc_ebuf_delete_word_right(b, clip);
		break;
	case TC_W_KILL_LINE:
		(void)tc_ebuf_kill_line(b, clip);
		break;
	case TC_W_DEL_TO_START:
		(void)tc_ebuf_delete_to_line_start(b, clip);
		break;
	case TC_W_DEL_TO_END:
		(void)tc_ebuf_delete_to_line_end(b, clip);
		break;
	case TC_W_ACCEPT_LINE:
		if (ctx->sh)
			(void)tc_abbr_try_expand(&ctx->sh->abbrs, b);
		if (b->len > 0 && buffer_incomplete(b->data, b->len)) {
			(void)tc_ebuf_insert(b, "\n", 1, true);
		} else {
			ctx->done = true;
			ctx->status = TC_EDIT_OK;
		}
		break;
	case TC_W_INSERT_NEWLINE:
		(void)tc_ebuf_insert(b, "\n", 1, true);
		break;
	case TC_W_CLEAR_SCREEN:
		(void)tam_tty_write(ctx->tty, "\x1b[H\x1b[2J", 7);
		tc_render_init(ctx->rs);
		break;
	case TC_W_OPEN_EDITOR:
		(void)open_in_external_editor(ctx->ed, ctx->sh, ctx->tty, b);
		tc_render_init(ctx->rs);
		break;
	case TC_W_COMMENT_LINE:
		(void)tc_ebuf_comment_line(b);
		ctx->done = true;
		ctx->status = TC_EDIT_OK;
		break;
	case TC_W_INSERT_VERBATIM:
		ctx->verbatim_next = true;
		break;
	case TC_W_GUIDANCE:
		ctx->ov_mode = (ctx->ov_mode == OV_GUIDANCE) ? OV_NONE : OV_GUIDANCE;
		break;
	case TC_W_EXECUTE:
	case TC_W_CHORD_COMPOSE:
		ctx->ov_mode = (ctx->ov_mode == OV_PALETTE) ? OV_NONE : OV_PALETTE;
		ctx->menu.stepping = false;
		ctx->menu.nsteps = 0;
		if (ctx->ov_mode == OV_PALETTE) {
			tc_actions_reload(ctx->ed->actions);
			ctx->menu.src = ctx->ed->actions;
		}
		break;
	case TC_W_CANCEL_MODE:
		if (ctx->ov_mode == OV_COMPLETE)
			ctx_reset_comp(ctx, true);
		else if (ctx->ov_mode != OV_NONE)
			ctx->ov_mode = OV_NONE;
		else
			tc_ebuf_sel_clear(b);
		break;
	case TC_W_QUIT:
		if (b->len == 0) {
			ctx->done = true;
			ctx->status = TC_EDIT_EOF;
		}
		break;
	case TC_W_BREAK:
		tc_ebuf_clear(b);
		ctx->done = true;
		ctx->status = TC_EDIT_CANCEL;
		break;
	case TC_W_FIND: {
		struct tc_history *h = ctx->sh ? ctx->sh->hist : NULL;
		if (h)
			(void)tc_hist_sync(h);
		ctx_free_search_saved(ctx);
		ctx->srch_saved = malloc(b->len + 1);
		if (ctx->srch_saved) {
			if (b->len > 0)
				memcpy(ctx->srch_saved, b->data, b->len);
			ctx->srch_saved[b->len] = '\0';
			ctx->srch_saved_len = b->len;
		}
		ctx->srch_idx = (h && h->count > 0) ? (ssize_t)h->count - 1 : -1;
		ctx->ov_mode = OV_SEARCH;
		break;
	}
	case TC_W_INSERT_LAST_ARG:
		insert_last_arg(ctx);
		break;
	case TC_W_COMPLETE_NEXT:
		run_complete(ctx, 1);
		break;
	case TC_W_COMPLETE_PREV:
		run_complete(ctx, -1);
		break;
	default:
		break;
	}
}

enum tc_edit_status tc_editor_readline(struct tc_editor *ed,
				       struct tc_shell *sh,
				       const char *ps1, const char *ps2,
				       const char *rps1,
				       char **out_line, size_t *out_len)
{
	*out_line = NULL;
	*out_len = 0;

	tam_tty_t tty;
	if (tam_tty_open(&tty, ed->in_fd, ed->out_fd) < 0)
		return TC_EDIT_ERR;
	if (tam_tty_raw(&tty, true) < 0) {
		tam_tty_close(&tty);
		return TC_EDIT_ERR;
	}
	(void)tam_tty_paste(&tty, true);
	(void)tam_tty_guide_watch(&tty); /* Meta+G reads as Ctrl+G */

	struct tc_edit_buf buf;
	tc_ebuf_init(&buf);
	struct tc_render_state rs;
	tc_render_init(&rs);
	tam_key_parser_t kp;
	tam_key_init(&kp);

	struct edit_ctx ctx = {
		.ed = ed,
		.sh = sh,
		.tty = &tty,
		.buf = &buf,
		.rs = &rs,
		.ov_mode = OV_NONE,
		.verbatim_next = false,
		.done = false,
		.status = TC_EDIT_OK,
		.hist_idx = -1,
		.last_arg_idx = -1,
		.srch_idx = -1,
		.comp_idx = -1,
	};

	char pal_query[64] = {0};
	size_t pal_len = 0;
	size_t pal_sel = 0;
	size_t pal_total = 0;
	unsigned pal_mods = 0;
	bool pal_has_key = false;
	tam_key_event_t pal_key = {0};
	char pal_overlay[3072] = {0};
	char srch_query[128] = {0};
	size_t srch_len = 0;
	char srch_overlay[256] = {0};
	char comp_overlay[1024] = {0};
	tam_key_event_t chord[TC_EDIT_CHORD_MAX];
	size_t chord_len = 0;

	struct tc_hl_cache hl_cache;
	tc_hl_cache_clear(&hl_cache);
	const char *hl_env = sh ? tc_var_get(&sh->vars, "TAM_CLAM_HIGHLIGHT") : NULL;
	const char *sg_env = sh ? tc_var_get(&sh->vars, "TAM_CLAM_SUGGEST") : NULL;
	bool want_hl = (!hl_env || strcmp(hl_env, "0") != 0) && tty.colors > 0;
	bool want_sg = (!sg_env || strcmp(sg_env, "0") != 0);
	ctx.want_sg = want_sg;
	unsigned char *styles = NULL;
	size_t styles_cap = 0;

	/* Key hints: tam-last's footer, or a dim line under the input. */
	enum tc_hint_mode hint_mode = tc_hints_mode(sh);
	if (hint_mode == TC_HINTS_FOOTER)
		(void)tc_hints_footer(ed->out_fd, &ed->keymap, false, false);
	else
		(void)tc_hints_footer_clear(ed->out_fd);
	char hint_line[1024] = {0};
	if (hint_mode == TC_HINTS_LINE)
		tc_hints_line(&ed->keymap, tty.cols, false,
			      hint_line, sizeof(hint_line));
	/* Whether the hints now name the key that accepts a suggestion. */
	bool hint_sg = false;

	const char *ov = hint_line[0] ? hint_line : NULL;
	rs.overlay_dim = ov != NULL;
	(void)tc_render_draw(&rs, &tty, &buf, ps1, ps2, rps1, NULL, NULL, ov);

	while (!ctx.done) {
		if (tc_sigwinch_seen) {
			tc_sigwinch_seen = 0;
			(void)tam_tty_size(&tty, NULL, NULL);
			if (ov == hint_line)
				tc_hints_line(&ed->keymap, tty.cols, hint_sg,
					      hint_line, sizeof(hint_line));
			(void)tc_render_draw(&rs, &tty, &buf, ps1, ps2, rps1,
					     want_hl ? styles : NULL, ctx.ghost, ov);
		}
		if (tc_sigint_seen) {
			tc_sigint_seen = 0;
			tc_ebuf_clear(&buf);
			ctx.done = true;
			ctx.status = TC_EDIT_CANCEL;
			break;
		}

		/* Zero-CPU idle wait (-1) unless disambiguating a pending ESC. */
		int timeout_ms = tam_key_pending(&kp) > 0 ? 50 : -1;
		unsigned char raw[64];
		int n = tam_tty_read(&tty, raw, sizeof(raw), timeout_ms);
		if (n < 0) {
			ctx.done = true;
			ctx.status = TC_EDIT_EOF;
			break;
		}
		bool dirty = false;
		if (n == 0) {
			if (tc_sigwinch_seen || tc_sigint_seen)
				continue;
			/* A lone Esc cancels; anything else released on the
			 * timeout (Alt+[ from a cut-off sequence) is not Esc. */
			tam_key_event_t tev;
			if (tam_key_timeout(&kp, &tev) == 1 &&
			    tev.type == TAM_KEY_ESC) {
				if (ctx.ov_mode == OV_COMPLETE) {
					ctx_reset_comp(&ctx, true);
				} else if (ctx.ov_mode == OV_SEARCH) {
					if (ctx.srch_saved)
						(void)tc_ebuf_set(&buf, ctx.srch_saved,
								  ctx.srch_saved_len);
					ctx_free_search_saved(&ctx);
					srch_len = 0;
					srch_query[0] = '\0';
					ctx.ov_mode = OV_NONE;
				} else if (ctx.ov_mode != OV_NONE) {
					ctx.ov_mode = OV_NONE;
					pal_len = 0;
					pal_query[0] = '\0';
					pal_sel = 0;
					pal_mods = 0;
					pal_has_key = false;
				} else {
					tc_ebuf_sel_clear(&buf);
				}
				chord_len = 0;
				dirty = true;
			}
		}

		/* The parser takes what fits; handle its events, then feed the
		 * rest. Pasted text arrives as TAM_KEY_PASTE and is never read as
		 * keys. */
		size_t fed = 0;
		do {
		if (n > 0 && fed < (size_t)n) {
			int took = tam_key_feed(&kp, raw + fed, (size_t)n - fed);
			fed = took < 0 ? (size_t)n : fed + (size_t)took;
		}
		tam_key_event_t ev;
		while (!ctx.done && tam_key_next(&kp, &ev) == 1) {
			dirty = true;

			if (ev.type == TAM_KEY_PASTE_BEGIN || ev.type == TAM_KEY_PASTE_END)
				continue;
			if (ev.type == TAM_KEY_PASTE) {
				(void)paste_insert(&buf, ev.text, ev.len);
				continue;
			}
			if (ev.type == TAM_KEY_MOUSE)
				continue;

			if (ctx.verbatim_next) {
				ctx.verbatim_next = false;
				if (ev.type == TAM_KEY_CHAR && ev.mods == 0) {
					(void)tc_ebuf_insert_cp(&buf, ev.codepoint, true);
				} else if (ev.type == TAM_KEY_TAB) {
					(void)tc_ebuf_insert(&buf, "\t", 1, true);
				} else if (ev.type == TAM_KEY_ENTER) {
					(void)tc_ebuf_insert(&buf, "\n", 1, true);
				} else if (ev.type == TAM_KEY_ESC) {
					(void)tc_ebuf_insert(&buf, "\x1b", 1, true);
				}
				continue;
			}

			if (ctx.ov_mode == OV_PALETTE) {
				if (ev.type == TAM_KEY_ESC) {
					ctx.ov_mode = OV_NONE;
					pal_len = 0;
					pal_query[0] = '\0';
					pal_sel = 0;
					pal_mods = 0;
					pal_has_key = false;
				} else if (ev.type == TAM_KEY_TAB && ev.mods == 0 &&
					   !ctx.menu.stepping) {
					pal_mods = next_chord_mods(pal_mods);
					pal_has_key = false;
					pal_len = 0;
					pal_query[0] = '\0';
					pal_sel = 0;
				} else if (ev.type == TAM_KEY_ENTER) {
					struct menu_choice c = build_palette_overlay(
						&ed->keymap, pal_query, pal_mods, pal_has_key,
						&pal_key, &pal_sel, &pal_total,
						pal_overlay, sizeof(pal_overlay), &ctx.menu);
					/* An unavailable text stays listed. */
					if (c.action && tc_actions_blocked(c.action))
						continue;
					pal_len = 0;
					pal_query[0] = '\0';
					pal_sel = 0;
					pal_mods = 0;
					pal_has_key = false;
					if (c.enter_sequences) {
						ctx.menu.stepping = true;
						continue;
					}
					ctx.ov_mode = OV_NONE;
					if (c.action)
						insert_action(&ctx, c.action);
					else if (c.widget != TC_W_NONE &&
						 c.widget != TC_W_EXECUTE &&
						 c.widget != TC_W_CHORD_COMPOSE)
						dispatch_widget(&ctx, c.widget);
				} else if (ctx.menu.stepping && ev.type == TAM_KEY_BACKSPACE) {
					if (ctx.menu.nsteps > 0)
						ctx.menu.nsteps--;
					else
						ctx.ov_mode = OV_NONE;
					pal_sel = 0;
				} else if (ctx.menu.stepping && ev.type == TAM_KEY_CHAR) {
					sequence_key(&ctx, &ev, &pal_sel);
				} else if (ev.type == TAM_KEY_BACKSPACE && pal_mods == 0) {
					if (pal_len > 0) {
						pal_query[--pal_len] = '\0';
						pal_sel = 0;
					} else {
						ctx.ov_mode = OV_NONE;
						pal_sel = 0;
					}
				} else if (pal_mods != 0) {
					if (ev.type == TAM_KEY_BACKSPACE && pal_has_key) {
						pal_has_key = false;
					} else {
						pal_key = ev;
						pal_key.mods = pal_mods;
						if (pal_key.type == TAM_KEY_CHAR &&
						    (pal_mods & TAM_MOD_CTRL) &&
						    pal_key.codepoint == '\\') {
							pal_key.codepoint = '|';
							pal_key.mods &= ~(unsigned)TAM_MOD_SHIFT;
						} else if (pal_key.type == TAM_KEY_CHAR &&
							   (pal_mods & TAM_MOD_CTRL) &&
							   pal_key.codepoint >= 'A' &&
							   pal_key.codepoint <= 'Z') {
							pal_key.codepoint =
								(uint32_t)(pal_key.codepoint - 'A' + 'a');
							pal_key.mods &= ~(unsigned)TAM_MOD_SHIFT;
						} else if (pal_key.type == TAM_KEY_CHAR &&
							   (pal_mods & TAM_MOD_ALT) &&
							   !(pal_mods & TAM_MOD_CTRL)) {
							if (pal_mods & TAM_MOD_SHIFT) {
								if (pal_key.codepoint >= 'a' &&
								    pal_key.codepoint <= 'z')
									pal_key.codepoint =
										(uint32_t)(pal_key.codepoint - 'a' + 'A');
							} else if (pal_key.codepoint >= 'A' &&
								   pal_key.codepoint <= 'Z') {
								pal_key.codepoint =
									(uint32_t)(pal_key.codepoint - 'A' + 'a');
							}
							pal_key.mods &= ~(unsigned)TAM_MOD_SHIFT;
						}
						pal_has_key = true;
						pal_sel = 0;
					}
				} else if (ev.type == TAM_KEY_UP) {
					if (pal_total > 0)
						pal_sel = (pal_sel == 0) ? (pal_total - 1) : (pal_sel - 1);
				} else if (ev.type == TAM_KEY_DOWN) {
					if (pal_total > 0)
						pal_sel = (pal_sel + 1) % pal_total;
				} else if (ev.type == TAM_KEY_CHAR && ev.mods == 0 &&
					   ev.codepoint >= 0x20 && ev.codepoint < 0x7F) {
					if (pal_len + 1 < sizeof(pal_query)) {
						pal_query[pal_len++] = (char)ev.codepoint;
						pal_query[pal_len] = '\0';
						pal_sel = 0;
					}
				}
				continue;
			}

			if (ctx.ov_mode == OV_SEARCH) {
				struct tc_history *h = sh ? sh->hist : NULL;
				if (ev.type == TAM_KEY_ESC) {
					if (ctx.srch_saved)
						(void)tc_ebuf_set(&buf, ctx.srch_saved,
								  ctx.srch_saved_len);
					ctx_free_search_saved(&ctx);
					srch_len = 0;
					srch_query[0] = '\0';
					ctx.ov_mode = OV_NONE;
				} else if (ev.type == TAM_KEY_ENTER) {
					ctx_free_search_saved(&ctx);
					srch_len = 0;
					srch_query[0] = '\0';
					ctx.ov_mode = OV_NONE;
				} else if ((ev.type == TAM_KEY_CHAR &&
					    ev.mods == TAM_MOD_CTRL && ev.codepoint == 'f') ||
					   (ev.type == TAM_KEY_CHAR &&
					    ev.mods == TAM_MOD_ALT && ev.codepoint == 'n')) {
					if (ctx.srch_idx > 0)
						search_apply(&ctx, srch_query,
							     ctx.srch_idx - 1, -1);
				} else if (ev.type == TAM_KEY_CHAR &&
					   ev.mods == TAM_MOD_ALT && ev.codepoint == 'N') {
					if (h && ctx.srch_idx >= 0 &&
					    (size_t)(ctx.srch_idx + 1) < h->count)
						search_apply(&ctx, srch_query,
							     ctx.srch_idx + 1, 1);
				} else if (ev.type == TAM_KEY_BACKSPACE) {
					if (srch_len > 0) {
						srch_query[--srch_len] = '\0';
						if (h && h->count > 0)
							search_apply(&ctx, srch_query,
								     (ssize_t)h->count - 1, -1);
					}
				} else if (ev.type == TAM_KEY_CHAR && ev.mods == 0 &&
					   ev.codepoint >= 0x20 && ev.codepoint < 0x7F) {
					if (srch_len + 1 < sizeof(srch_query)) {
						srch_query[srch_len++] = (char)ev.codepoint;
						srch_query[srch_len] = '\0';
						if (h && h->count > 0)
							search_apply(&ctx, srch_query,
								     (ssize_t)h->count - 1, -1);
					}
				}
				continue;
			}

			/* Plain printable characters insert directly when not in a chord. */
			if (chord_len == 0 && ev.type == TAM_KEY_CHAR && ev.mods == 0) {
				ctx_reset_hist_browse(&ctx);
				ctx_reset_last_arg(&ctx);
				ctx_reset_comp(&ctx, false);
				if (ctx.ov_mode == OV_GUIDANCE)
					ctx.ov_mode = OV_NONE;
				if (ev.codepoint == ' ' && sh)
					(void)tc_abbr_try_expand(&sh->abbrs, &buf);
				(void)tc_ebuf_insert_cp(&buf, ev.codepoint, true);
				continue;
			}

			if (chord_len < TC_EDIT_CHORD_MAX)
				chord[chord_len++] = ev;
			enum tc_widget w = TC_W_NONE;
			enum tc_bind_match m =
				tc_keymap_lookup(&ed->keymap, chord, chord_len, &w);
			if (m == TC_MATCH_EXACT) {
				chord_len = 0;
				if (ctx.ov_mode == OV_GUIDANCE && w != TC_W_GUIDANCE)
					ctx.ov_mode = OV_NONE;
				dispatch_widget(&ctx, w);
			} else if (m == TC_MATCH_NONE) {
				chord_len = 0;
			}
		}
		} while (!ctx.done && n > 0 && fed < (size_t)n);

		if (dirty && !ctx.done) {
			if (want_sg && ctx.ov_mode == OV_NONE &&
			    !buf.has_mark && buf.cursor == buf.len && buf.len > 0)
				ctx.ghost = tc_suggest_history(sh, buf.data, buf.len);
			else
				ctx.ghost = NULL;
			bool sg = ctx.ghost && *ctx.ghost;
			if (sg != hint_sg) {
				hint_sg = sg;
				if (hint_mode == TC_HINTS_FOOTER)
					(void)tc_hints_footer(ed->out_fd,
							      &ed->keymap,
							      false, sg);
				else if (hint_mode == TC_HINTS_LINE)
					tc_hints_line(&ed->keymap, tty.cols, sg,
						      hint_line,
						      sizeof(hint_line));
			}
		}

		if (ctx.ov_mode == OV_GUIDANCE) {
			ov = guidance_text;
		} else if (ctx.ov_mode == OV_PALETTE) {
			(void)build_palette_overlay(&ed->keymap, pal_query, pal_mods,
						    pal_has_key, &pal_key, &pal_sel,
						    &pal_total, pal_overlay,
						    sizeof(pal_overlay), &ctx.menu);
			ov = pal_overlay;
		} else if (ctx.ov_mode == OV_SEARCH) {
			build_search_overlay(&ctx, srch_query, srch_overlay, sizeof(srch_overlay));
			ov = srch_overlay;
		} else if (ctx.ov_mode == OV_COMPLETE) {
			build_comp_overlay(&ctx, comp_overlay, sizeof(comp_overlay));
			ov = comp_overlay;
		} else {
			ov = hint_line[0] ? hint_line : NULL;
		}
		rs.overlay_dim = ov != NULL && ov == hint_line;

		if (dirty && !ctx.done) {
			unsigned char *use_styles = NULL;
			if (want_hl && buf.len > 0) {
				if (buf.len > styles_cap) {
					unsigned char *ns = realloc(styles, buf.len);
					if (ns) {
						styles = ns;
						styles_cap = buf.len;
					}
				}
				if (styles && styles_cap >= buf.len) {
					tc_highlight_line(sh, &hl_cache,
							  buf.data, buf.len, styles);
					use_styles = styles;
				}
			}
			(void)tc_render_draw(&rs, &tty, &buf, ps1, ps2, rps1,
					     use_styles, ctx.ghost, ov);
		}
	}

	free(styles);

	/* Commit final visual line (no overlay, no selection) before leaving raw mode. */
	if (ctx.status == TC_EDIT_OK) {
		(void)tc_render_finish(&rs, &tty, &buf, ps1, ps2);
		/* The footer shows the running command's keys. */
		bool blank = true;
		for (size_t i = 0; i < buf.len && blank; i++)
			blank = buf.data[i] == ' ' || buf.data[i] == '\t' ||
				buf.data[i] == '\n';
		if (hint_mode == TC_HINTS_FOOTER && !blank)
			(void)tc_hints_footer(ed->out_fd, &ed->keymap, true,
					      false);
		char *copy = malloc(buf.len + 1);
		if (!copy) {
			ctx.status = TC_EDIT_ERR;
		} else {
			if (buf.len > 0)
				memcpy(copy, buf.data, buf.len);
			copy[buf.len] = '\0';
			*out_line = copy;
			*out_len = buf.len;
		}
	} else {
		(void)tc_render_finish(&rs, &tty, &buf, ps1, ps2);
	}

	ctx_reset_hist_browse(&ctx);
	ctx_free_search_saved(&ctx);
	ctx_reset_comp(&ctx, false);
	tc_ebuf_finish(&buf);
	tam_tty_close(&tty);
	return ctx.status;
}

int tc_bi_bind(struct tc_shell *sh, int argc, char **argv, unsigned long line)
{
	struct tc_keymap local_km;
	struct tc_keymap *km = sh->editor ? &sh->editor->keymap : &local_km;
	if (!sh->editor)
		tc_keymap_init_defaults(&local_km);

	if (argc == 1) {
		for (size_t i = 0; i < km->count; i++) {
			char keybuf[128];
			if (tc_key_seq_format(&km->binds[i].seq, keybuf, sizeof(keybuf)) < 0)
				continue;
			const struct tc_widget_info *w = tc_widget_info_by_id(km->binds[i].widget);
			char out[256];
			int n = snprintf(out, sizeof(out), "bind %s %s\n",
					 keybuf, w ? w->name : "noop");
			if (n > 0 && tc_write_all(STDOUT_FILENO, out, (size_t)n) < 0)
				return 1;
		}
		return 0;
	}

	if (argc == 3 && strcmp(argv[1], "-u") == 0) {
		struct tc_key_seq seq;
		if (tc_key_seq_parse(argv[2], &seq) < 0) {
			tc_error(sh, line, "bind: invalid key sequence: %s", argv[2]);
			return TC_STATUS_USAGE;
		}
		(void)tc_keymap_unbind(km, &seq);
		return 0;
	}

	if (argc == 3) {
		struct tc_key_seq seq;
		if (tc_key_seq_parse(argv[1], &seq) < 0) {
			tc_error(sh, line, "bind: invalid key sequence: %s", argv[1]);
			return TC_STATUS_USAGE;
		}
		enum tc_widget w = tc_widget_by_name(argv[2]);
		if (w == TC_W_NONE) {
			tc_error(sh, line, "bind: unknown widget: %s", argv[2]);
			return TC_STATUS_USAGE;
		}
		if (tc_keymap_bind(km, &seq, w) < 0) {
			tc_error(sh, line, "bind: keymap full");
			return 1;
		}
		return 0;
	}

	tc_error(sh, line, "usage: bind [KEY WIDGET | -u KEY]");
	return TC_STATUS_USAGE;
}
