/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Key hints at the interactive prompt (0.4.14): in tam-last, a footer row
 * that tam-last draws below its grid (OSC 7777); elsewhere, a dim line
 * under the command being edited. TAM_CLAM_HINTS=0 turns both off. */
#ifndef TAM_CLAM_HINTS_H
#define TAM_CLAM_HINTS_H

#include <stdbool.h>
#include <stddef.h>

struct tc_shell;
struct tc_keymap;

enum tc_hint_mode {
	TC_HINTS_OFF,
	TC_HINTS_LINE,   /* dim line under the input */
	TC_HINTS_FOOTER, /* tam-last's footer row */
};

/* Where hints go for this shell now: off when TAM_CLAM_HINTS is 0 or off,
 * the footer when TERM_PROGRAM is tam-last and TAM_LAST_FOOTER is 1
 * (and not inside tmux), else the line. */
enum tc_hint_mode tc_hints_mode(struct tc_shell *sh);

/* The hint line for a terminal cols cells wide: key hints from km on the
 * left, whole hints only, and the version on the right, at least eight
 * spaces apart and cols - 1 cells in all. suggestion says a history
 * suggestion is showing, which adds the key that accepts it. */
void tc_hints_line(const struct tc_keymap *km, int cols, bool suggestion,
		   char *out, size_t cap);

/* The footer's left text: editing keys at the prompt, or the keys for
 * the running command when busy. */
void tc_hints_footer_text(const struct tc_keymap *km, bool busy,
			  bool suggestion, char *out, size_t cap);

/* Ask tam-last for the footer on fd. */
int tc_hints_footer(int fd, const struct tc_keymap *km, bool busy,
		    bool suggestion);

/* Remove the footer if this process has shown one. */
int tc_hints_footer_clear(int fd);

#endif
