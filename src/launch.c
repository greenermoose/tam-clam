/* SPDX-License-Identifier: GPL-3.0-or-later */
#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <tam.h>
#include <unistd.h>

#include "tam-clam/launch.h"

enum { CONNECT_MS = 50, FILE_MAX = 1024 * 1024 };

static const char *env_get(char *const envp[], const char *name)
{
	size_t n = strlen(name);
	for (; *envp; envp++)
		if (strncmp(*envp, name, n) == 0 && (*envp)[n] == '=')
			return *envp + n + 1;
	return NULL;
}

/* It prints something and ends, or works without a window. */
static bool no_window(char *const argv[])
{
	static const char *const words[] = {"-h", "--help", "-v", "-V",
		"--version", "--product-version", NULL};
	for (size_t i = 1; argv[i] && strcmp(argv[i], "--") != 0; i++) {
		if (strncmp(argv[i], "--headless", 10) == 0)
			return true;
		for (size_t k = 0; words[k]; k++)
			if (strcmp(argv[i], words[k]) == 0)
				return true;
	}
	return false;
}

/* Whether a line of the file has this name in field `field`, from 0. */
static bool listed(const char *dir, const char *file, int field, const char *name)
{
	char path[PATH_MAX];
	int size = snprintf(path, sizeof(path), "%s/tamlinux/%s", dir, file);
	char *text = size > 0 && (size_t)size < sizeof(path) ?
		tam_fs_read(path, FILE_MAX, NULL) : NULL;
	size_t n = strlen(name);
	bool found = false;
	for (const char *line = text; line && *line && !found;) {
		const char *end = line + strcspn(line, "\n"), *at = line;
		for (int i = 0; i < field && at < end; i++) {
			at += strcspn(at, "\t\n");
			at += *at == '\t';
		}
		found = strncmp(at, name, n) == 0 && at[n] == '\t';
		line = *end ? end + 1 : NULL;
	}
	free(text);
	return found;
}

/* The dock lists the installed programs, and tam-pane remembers the ones that
 * opened a window. */
static bool opens_windows(char *const envp[], const char *name)
{
	const char *state = env_get(envp, "XDG_STATE_HOME"), *home = env_get(envp, "HOME");
	char dir[PATH_MAX - 64];
	int n = state && *state == '/' ? snprintf(dir, sizeof(dir), "%s", state) :
		home && *home == '/' ? snprintf(dir, sizeof(dir), "%s/.local/state", home) : -1;
	return n > 0 && (size_t)n < sizeof(dir) &&
		(listed(dir, "programs", 0, name) || listed(dir, "launch-times", 1, name));
}

char **tc_launch_notice(char *const argv[], char **envp)
{
	static const char *const keys[] = {"TAM_LAUNCH_ID=", "XDG_ACTIVATION_TOKEN="};
	const char *path = env_get(envp, "TAM_PANE_SOCKET");
	const char *slash = strrchr(argv[0], '/'), *name = slash ? slash + 1 : argv[0];
	if (!path || !*path || !*name || name[strcspn(name, " \t\r\n")] ||
	    no_window(argv) || !opens_windows(envp, name))
		return envp;

	unsigned char random[16];
	char id[33], line[256];
	if (tam_random_bytes(random, sizeof(random)) != 0)
		return envp;
	for (size_t i = 0; i < sizeof(random); i++)
		snprintf(id + 2 * i, 3, "%02x", random[i]);
	int size = snprintf(line, sizeof(line), "launch new id=%s pid=%ld name=%s\n",
		id, (long)getpid(), name);

	/* The new environment first: without the ID in it, no frame is asked for. */
	size_t n = 0;
	while (envp[n])
		n++;
	char **out = malloc((n + 3) * sizeof(*out));
	char *own = malloc(2 * 64);
	if (!out || !own || size < 0 || (size_t)size >= sizeof(line)) {
		free(out);
		free(own);
		return envp;
	}
	size_t kept = 0;
	for (size_t i = 0; i < n; i++)
		if (strncmp(envp[i], keys[0], strlen(keys[0])) != 0 &&
		    strncmp(envp[i], keys[1], strlen(keys[1])) != 0)
			out[kept++] = envp[i];
	for (size_t i = 0; i < 2; i++) {
		out[kept++] = own + 64 * i;
		snprintf(own + 64 * i, 64, "%s%s", keys[i], id);
	}
	out[kept] = NULL;

	int fd = tam_sock_connect(path, CONNECT_MS);
	bool sent = fd >= 0 && send(fd, line, (size_t)size,
		MSG_NOSIGNAL | MSG_DONTWAIT) == (ssize_t)size;
	if (fd >= 0)
		close(fd);
	if (sent)
		return out;
	free(out);
	free(own);
	return envp;
}
