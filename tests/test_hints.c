/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Key hints (0.4.14): the hint line, the footer text and sequence, and
 * where hints go. */
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#include "check.h"
#include "tam-clam/edit.h"
#include "tam-clam/hints.h"
#include "tam-clam/shell.h"
#include "tam-clam/var.h"

#define DOT " \xc2\xb7 "
#define VERSION_TEXT "tam-clam v" TC_VERSION

static void set(struct tc_shell *sh, const char *name, const char *value)
{
	CHECK(tc_var_set(&sh->vars, name, value, 0) == TC_VAR_OK);
}

/* The line is keys, then spaces, then the version, cols - 1 cells wide. */
static void check_line(const struct tc_keymap *km, int cols, bool suggestion,
		       const char *keys)
{
	char out[1024], want[1024];
	int cells = 0;
	for (const char *p = keys; *p; p++)
		if (((unsigned char)*p & 0xC0) != 0x80)
			cells++;
	int pad = cols - 1 - cells - (int)strlen(VERSION_TEXT);
	snprintf(want, sizeof(want), "%s%*s%s", keys, pad, "", VERSION_TEXT);
	tc_hints_line(km, cols, suggestion, out, sizeof(out));
	CHECK(strcmp(out, want) == 0);
}

static void test_line(void)
{
	struct tc_keymap km;
	tc_keymap_init_defaults(&km);
	char out[1024];
	int vw = (int)strlen(VERSION_TEXT);

	check_line(&km, 200, false, "Tab complete" DOT "Ctrl+G keys" DOT
		   "Ctrl+F search history" DOT "Alt+E edit in editor" DOT
		   "Ctrl+Q exit" DOT "command help");
	/* A showing suggestion adds the accept key first. */
	check_line(&km, 200, true, "End accept" DOT "Tab complete" DOT
		   "Ctrl+G keys" DOT "Ctrl+F search history" DOT
		   "Alt+E edit in editor" DOT "Ctrl+Q exit" DOT
		   "command help");

	/* Whole hints only, at least eight spaces before the version. */
	check_line(&km, vw + 1, false, "");
	check_line(&km, vw + 8 + 12, false, "");
	check_line(&km, vw + 8 + 12 + 1, false, "Tab complete");
	tc_hints_line(&km, vw, false, out, sizeof(out));
	CHECK(out[0] == '\0');

	/* A small buffer is never overrun. */
	char small[32];
	tc_hints_line(&km, 500, true, small, sizeof(small));
	CHECK(strlen(small) == sizeof(small) - 1);
	CHECK(strstr(small, VERSION_TEXT) != NULL);

	/* The hints follow bind: a moved key shows its new name, an unbound
	 * one drops out. */
	struct tc_key_seq seq;
	CHECK(tc_key_seq_parse("Ctrl+G", &seq) == 0);
	CHECK(tc_keymap_unbind(&km, &seq));
	CHECK(tc_key_seq_parse("Alt+H", &seq) == 0);
	CHECK(tc_keymap_bind(&km, &seq, TC_W_GUIDANCE) == 0);
	tc_hints_line(&km, 200, false, out, sizeof(out));
	CHECK(strstr(out, "Alt+H keys") != NULL && strstr(out, "Ctrl+G") == NULL);
	CHECK(tc_keymap_unbind(&km, &seq));
	tc_hints_line(&km, 200, false, out, sizeof(out));
	CHECK(strstr(out, "keys") == NULL && strstr(out, "Tab complete") != NULL);
}

static void test_footer(void)
{
	struct tc_keymap km;
	tc_keymap_init_defaults(&km);
	char out[256];

	tc_hints_footer_text(&km, false, false, out, sizeof(out));
	CHECK(strcmp(out, "Tab complete" DOT "Ctrl+G keys" DOT
		     "Ctrl+F search history" DOT "Alt+E edit in editor" DOT
		     "Ctrl+Q exit" DOT "command help") == 0);
	tc_hints_footer_text(&km, false, true, out, sizeof(out));
	CHECK(strncmp(out, "End accept" DOT "Tab complete", 26) == 0);
	tc_hints_footer_text(&km, true, false, out, sizeof(out));
	CHECK(strcmp(out, "Ctrl+\\ interrupt" DOT "Ctrl+P pause") == 0);

	/* The sequence on the wire, and clearing only what was shown. */
	int p[2];
	CHECK(pipe(p) == 0);
	CHECK(tc_hints_footer_clear(p[1]) == 0); /* nothing shown yet */
	CHECK(tc_hints_footer(p[1], &km, true, false) == 0);
	CHECK(tc_hints_footer_clear(p[1]) == 0);
	CHECK(tc_hints_footer_clear(p[1]) == 0); /* already cleared */
	close(p[1]);
	char got[512];
	ssize_t n = read(p[0], got, sizeof(got) - 1);
	close(p[0]);
	CHECK(n > 0);
	got[n > 0 ? n : 0] = '\0';
	CHECK(strcmp(got, "\x1b]7777;footer;tam-clam v" TC_VERSION ";"
		     "Ctrl+\\ interrupt" DOT "Ctrl+P pause\x1b\\"
		     "\x1b]7777;footer\x1b\\") == 0);
}

static void test_mode(void)
{
	struct tc_shell sh;
	tc_shell_init(&sh, "test");
	set(&sh, "TAM_CLAM_HINTS", "");
	set(&sh, "TERM_PROGRAM", "xterm");
	set(&sh, "TAM_LAST_FOOTER", "");
	set(&sh, "TMUX", "");
	CHECK(tc_hints_mode(&sh) == TC_HINTS_LINE);
	set(&sh, "TERM_PROGRAM", "tam-last");
	CHECK(tc_hints_mode(&sh) == TC_HINTS_LINE); /* older tam-last */
	set(&sh, "TAM_LAST_FOOTER", "1");
	CHECK(tc_hints_mode(&sh) == TC_HINTS_FOOTER);
	set(&sh, "TMUX", "/tmp/tmux-1000/default,1,0");
	CHECK(tc_hints_mode(&sh) == TC_HINTS_LINE);
	set(&sh, "TMUX", "");
	set(&sh, "TAM_CLAM_HINTS", "0");
	CHECK(tc_hints_mode(&sh) == TC_HINTS_OFF);
	set(&sh, "TAM_CLAM_HINTS", "off");
	CHECK(tc_hints_mode(&sh) == TC_HINTS_OFF);
	set(&sh, "TAM_CLAM_HINTS", "1");
	CHECK(tc_hints_mode(&sh) == TC_HINTS_FOOTER);
	CHECK(tc_hints_mode(NULL) == TC_HINTS_OFF);
	tc_shell_finish(&sh);
}

int main(void)
{
	test_line();
	test_footer();
	test_mode();
	CHECK_DONE("test_hints");
}
