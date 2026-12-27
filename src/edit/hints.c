/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Key hints at the interactive prompt: the hint line and tam-last's
 * footer. Key names come from the live keymap, so bind changes show. */
#include <stdio.h>
#include <string.h>

#include "tam-clam/edit.h"
#include "tam-clam/hints.h"
#include "tam-clam/shell.h"
#include "tam-clam/var.h"

#ifndef TC_VERSION
#define TC_VERSION "unknown"
#endif

/* Whether this process has a footer up, so exit and exec can remove it. */
static bool footer_shown;

static const struct {
	enum tc_widget w;
	const char *label;
} idle_hints[] = {
	{TC_W_COMPLETE_NEXT, "complete"},
	{TC_W_GUIDANCE, "keys"},
	{TC_W_FIND, "search history"},
	{TC_W_OPEN_EDITOR, "edit in editor"},
	{TC_W_QUIT, "exit"},
};

/* Spaces that always separate the key hints from the version: one tab. */
#define HINT_GAP 8

/* The keys a running command answers to: the terminal's interrupt and
 * suspend characters, which the editor sets for children (edit.c). */
static const char busy_text[] = "Ctrl+\\ interrupt \xc2\xb7 Ctrl+P pause";

enum tc_hint_mode tc_hints_mode(struct tc_shell *sh)
{
	if (!sh)
		return TC_HINTS_OFF;
	const char *v = tc_var_get(&sh->vars, "TAM_CLAM_HINTS");
	if (v && (strcmp(v, "0") == 0 || strcmp(v, "off") == 0))
		return TC_HINTS_OFF;
	const char *tp = tc_var_get(&sh->vars, "TERM_PROGRAM");
	const char *tf = tc_var_get(&sh->vars, "TAM_LAST_FOOTER");
	const char *tmux = tc_var_get(&sh->vars, "TMUX");
	if (tp && strcmp(tp, "tam-last") == 0 && tf && strcmp(tf, "1") == 0 &&
	    !(tmux && *tmux))
		return TC_HINTS_FOOTER;
	return TC_HINTS_LINE;
}

/* Cells in s: every character here is one cell wide (ASCII key names and
 * the middle dot), so count characters, not bytes. */
static int cells(const char *s)
{
	int n = 0;
	for (; *s; s++)
		if (((unsigned char)*s & 0xC0) != 0x80)
			n++;
	return n;
}

/* Append "<key> <label>" to out, after sep when out is not empty, if the
 * result stays within max cells. Returns false when it did not fit. */
static bool add_hint(char *out, size_t cap, int max, const char *sep,
		     const char *key, const char *label)
{
	char piece[96];
	int n = key ? snprintf(piece, sizeof(piece), "%s%s %s",
			       out[0] ? sep : "", key, label)
		    : snprintf(piece, sizeof(piece), "%s%s",
			       out[0] ? sep : "", label);
	if (n <= 0 || (size_t)n >= sizeof(piece))
		return false;
	size_t len = strlen(out);
	if ((max >= 0 && cells(out) + cells(piece) > max) ||
	    len + (size_t)n + 1 > cap)
		return false;
	memcpy(out + len, piece, (size_t)n + 1);
	return true;
}

/* Key hints from km into out, whole hints only, within max cells (or no
 * limit when max < 0). */
static void add_key_hints(const struct tc_keymap *km, bool suggestion,
			  int max, char *out, size_t cap)
{
	static const char sep[] = " \xc2\xb7 ";
	char end[48];
	if (suggestion &&
	    tc_keymap_first_binding(km, TC_W_LINE_END, end, sizeof(end)) > 0 &&
	    !add_hint(out, cap, max, sep, end, "accept"))
		return;
	for (size_t i = 0; i < sizeof(idle_hints) / sizeof(idle_hints[0]); i++) {
		char key[48];
		if (tc_keymap_first_binding(km, idle_hints[i].w, key, sizeof(key)) <= 0)
			continue;
		if (!add_hint(out, cap, max, sep, key, idle_hints[i].label))
			return;
	}
	(void)add_hint(out, cap, max, sep, NULL, "command help");
}

void tc_hints_line(const struct tc_keymap *km, int cols, bool suggestion,
		   char *out, size_t cap)
{
	static const char version[] = "tam-clam v" TC_VERSION;
	if (!out || cap == 0)
		return;
	out[0] = '\0';
	int max = cols - 1;
	int vw = cells(version);
	if (vw > max || sizeof(version) > cap)
		return;
	/* Keys fill the left, leaving room for the gap and the version. */
	if (max - vw - HINT_GAP > 0 && cap > sizeof(version) + HINT_GAP)
		add_key_hints(km, suggestion, max - vw - HINT_GAP, out,
			      cap - sizeof(version) - HINT_GAP);
	size_t len = strlen(out);
	size_t pad = (size_t)(max - vw - cells(out));
	if (pad > cap - len - sizeof(version))
		pad = cap - len - sizeof(version);
	memset(out + len, ' ', pad);
	memcpy(out + len + pad, version, sizeof(version));
}

void tc_hints_footer_text(const struct tc_keymap *km, bool busy,
			  bool suggestion, char *out, size_t cap)
{
	if (!out || cap == 0)
		return;
	out[0] = '\0';
	if (busy) {
		(void)snprintf(out, cap, "%s", busy_text);
		return;
	}
	add_key_hints(km, suggestion, -1, out, cap);
}

int tc_hints_footer(int fd, const struct tc_keymap *km, bool busy,
		    bool suggestion)
{
	char left[256];
	tc_hints_footer_text(km, busy, suggestion, left, sizeof(left));
	char seq[400];
	int n = snprintf(seq, sizeof(seq), "\x1b]7777;footer;tam-clam v%s;%s\x1b\\",
			 TC_VERSION, left);
	if (n <= 0 || (size_t)n >= sizeof(seq))
		return -1;
	footer_shown = true;
	return tc_write_all(fd, seq, (size_t)n);
}

int tc_hints_footer_clear(int fd)
{
	if (!footer_shown)
		return 0;
	footer_shown = false;
	static const char seq[] = "\x1b]7777;footer\x1b\\";
	return tc_write_all(fd, seq, sizeof(seq) - 1);
}
