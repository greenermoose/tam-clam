/* SPDX-License-Identifier: GPL-3.0-or-later */
#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/un.h>
#include <unistd.h>

#include "check.h"
#include "tam-clam/launch.h"

static int server;

static void put(const char *dir, const char *name, const char *text)
{
	char path[512];
	snprintf(path, sizeof(path), "%s/%s", dir, name);
	FILE *f = fopen(path, "w");
	CHECK(f && fputs(text, f) >= 0 && fclose(f) == 0);
}

/* The notice that arrived, or "" when none did. */
static const char *notice(void)
{
	static char line[512];
	memset(line, 0, sizeof(line));
	int fd = accept(server, NULL, NULL);
	if (fd < 0)
		return "";
	CHECK(read(fd, line, sizeof(line) - 1) > 0);
	close(fd);
	return line;
}

#define TRY(env, ...) tc_launch_notice((char *[]){__VA_ARGS__, NULL}, env)

int main(void)
{
	char root[] = "/tmp/tam-clam-launch-XXXXXX", dir[128], sock[256], state[128];
	CHECK(mkdtemp(root) != NULL);
	snprintf(dir, sizeof(dir), "%s/tamlinux", root);
	CHECK(mkdir(dir, 0700) == 0);
	put(dir, "programs", "browser\torg.example.Browser\tBrowser\nsee\tsee\tSee\n");
	put(dir, "launch-times", "812\tpainter\tpainter\tpainter\tPainter\t1\n"
		"90\ttop.desktop\t\ttam-last\tTop\t1\nbroken line\n");

	struct sockaddr_un at = {.sun_family = AF_UNIX};
	snprintf(at.sun_path, sizeof(at.sun_path), "%s/sock", root);
	server = socket(AF_UNIX, SOCK_STREAM | SOCK_NONBLOCK, 0);
	CHECK(bind(server, (struct sockaddr *)&at, sizeof(at)) == 0 && listen(server, 8) == 0);
	snprintf(sock, sizeof(sock), "TAM_PANE_SOCKET=%s", at.sun_path);
	snprintf(state, sizeof(state), "XDG_STATE_HOME=%s", root);
	char *env[] = {"A=1", "TAM_LAUNCH_ID=old", sock, "XDG_ACTIVATION_TOKEN=old", state, NULL};

	char **got = TRY(env, "browser", "https://example.org");
	CHECK(got != env);
	char want[256], id[64] = "";
	const char *line = notice();
	CHECK(sscanf(line, "launch new id=%63s", id) == 1 && strlen(id) == 32);
	snprintf(want, sizeof(want), "launch new id=%s pid=%ld name=browser\n", id, (long)getpid());
	CHECK(strcmp(line, want) == 0);
	CHECK(strcmp(got[0], "A=1") == 0 && got[1] == sock && got[2] == state);
	snprintf(want, sizeof(want), "TAM_LAUNCH_ID=%s", id);
	CHECK(strcmp(got[3], want) == 0);
	snprintf(want, sizeof(want), "XDG_ACTIVATION_TOKEN=%s", id);
	CHECK(strcmp(got[4], want) == 0 && got[5] == NULL);
	free(got[3]);
	free(got);

	got = TRY(env, "/opt/bin/painter"); /* known from an earlier launch */
	CHECK(got != env && strstr(notice(), " name=painter\n"));
	if (got != env) {
		free(got[3]);
		free(got);
	}

	CHECK(TRY(env, "ls") == env);
	CHECK(TRY(env, "top") == env); /* a terminal program's window was the terminal's */
	CHECK(TRY(env, "browse") == env);
	CHECK(TRY(env, "browser", "--version") == env);
	CHECK(TRY(env, "browser", "--help") == env);
	CHECK(TRY(env, "browser", "--headless=new", "x") == env);
	CHECK(strcmp(notice(), "") == 0);
	got = TRY(env, "browser", "--", "--help");
	CHECK(got != env && *notice());
	if (got != env) {
		free(got[3]);
		free(got);
	}

	char *no_pane[] = {state, NULL}, *no_state[] = {sock, NULL};
	CHECK(TRY(no_pane, "browser") == no_pane);
	CHECK(TRY(no_state, "browser") == no_state);
	close(server);
	unlink(at.sun_path);
	CHECK(TRY(env, "browser") == env); /* tam-pane has gone */

	char path[256];
	snprintf(path, sizeof(path), "%s/programs", dir);
	unlink(path);
	snprintf(path, sizeof(path), "%s/launch-times", dir);
	unlink(path);
	rmdir(dir);
	CHECK(rmdir(root) == 0);
	CHECK_DONE("test_launch");
}
