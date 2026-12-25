/* SPDX-License-Identifier: GPL-3.0-or-later */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "check.h"
#include "tam-clam/actions.h"

static const char file_text[] =
	"version 1\n"
	"action one\n  context editor\n  sequence m s\n  text one\nend\n"
	"action two\n  context prompt\n  sequence m Shift+t\n  text two\nend\n"
	"action far\n  context editor\n  sequence F5\n  text far\nend\n"
	"action tab\n  context editor\n  text a\tb\nend\n"
	"action off\n  context editor\n  text off\n  disabled\nend\n"
	"action run\n  context prompt\n  command clear\nend\n"
	"action desk\n  context desktop\n  text desk\nend\n";

static tam_key_event_t ch(uint32_t cp, unsigned mods)
{
	tam_key_event_t ev = {0};
	ev.type = TAM_KEY_CHAR;
	ev.codepoint = cp;
	ev.mods = mods;
	return ev;
}

int main(void)
{
	char path[] = "/tmp/tam-clam-test-actions-XXXXXX";
	int fd = mkstemp(path);
	CHECK(fd >= 0);
	CHECK(write(fd, file_text, sizeof(file_text) - 1) ==
	      (ssize_t)(sizeof(file_text) - 1));
	close(fd);
	setenv("TAMLINUX_ACTIONS_FILE", path, 1);
	setenv("XDG_DATA_HOME", "/nonexistent/data", 1);

	struct tc_actions *a = tc_actions_new();
	CHECK(a != NULL);
	tc_actions_reload(a);
	CHECK(tc_actions_error(a) == NULL);
	CHECK(strlen(tc_actions_hash(a)) == 8);

	/* Commands, disabled entries and other contexts stay out. */
	const struct tam_action_entry *rows[16];
	size_t n = tc_actions_search(a, "", rows, 16);
	CHECK(n == 4);
	CHECK(n > 0 && strcmp(rows[0]->id, "two") == 0);
	n = tc_actions_search(a, "tab", rows, 16);
	CHECK(n == 1 && tc_actions_blocked(rows[0]) != NULL);

	struct tam_action_key steps[2];
	tam_key_event_t ev = ch('m', 0);
	CHECK(tc_actions_step(&ev, &steps[0]));
	ev = ch('T', 0);
	CHECK(tc_actions_step(&ev, &steps[1]));
	bool complete = false;
	CHECK(tc_actions_sequence(a, steps, 1, rows, 16, &complete) == 2);
	CHECK(!complete);
	n = tc_actions_sequence(a, steps, 2, rows, 16, &complete);
	CHECK(n == 1 && complete && strcmp(rows[0]->id, "two") == 0);

	/* At the start an unreachable sequence is listed last, with a note. */
	n = tc_actions_sequence(a, NULL, 0, rows, 16, &complete);
	CHECK(n == 3 && strcmp(rows[2]->id, "far") == 0);
	char label[32];
	tc_actions_remaining(rows[2], NULL, 0, label, sizeof(label));
	CHECK(strcmp(label, "use search") == 0);

	/* Ctrl+M is Enter to a terminal, so it is no step. */
	ev = ch('m', TAM_MOD_CTRL);
	CHECK(!tc_actions_step(&ev, &steps[0]));

	tc_actions_printable("a\x1b[b\xc2\x9b" "c", label, sizeof(label));
	CHECK(strcmp(label, "a[bc") == 0);

	tc_actions_free(a);
	unlink(path);
	CHECK_DONE("test_actions");
}
