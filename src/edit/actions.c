/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Loading, filtering and sequence matching of shared text actions. The file
 * format is tam-idol's; libtam-actions parses and checks it. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "tam-clam/actions.h"

struct tc_actions {
	tam_actions_t *set; /* last good set, or NULL */
	char error[256];
	char hash[9];
};

/* The prompt's own entries come first. */
static const char *const contexts[] = {"prompt", "editor"};
#define NCONTEXTS (sizeof(contexts) / sizeof(contexts[0]))

struct tc_actions *tc_actions_new(void)
{
	return calloc(1, sizeof(struct tc_actions));
}

void tc_actions_free(struct tc_actions *a)
{
	if (!a)
		return;
	tam_actions_free(a->set);
	free(a);
}

/* C1 controls are U+0080..U+009F: C2 80 .. C2 9F in UTF-8. */
static bool is_c1(const unsigned char *p, size_t left)
{
	return left >= 2 && p[0] == 0xC2 && p[1] >= 0x80 && p[1] <= 0x9F;
}

void tc_actions_printable(const char *s, char *out, size_t cap)
{
	size_t len = s ? strlen(s) : 0, w = 0;
	const unsigned char *p = (const unsigned char *)s;
	for (size_t i = 0; i < len && w + 1 < cap; i++) {
		if (is_c1(p + i, len - i)) {
			i++;
			continue;
		}
		if (p[i] < 0x20 || p[i] == 0x7F)
			continue;
		out[w++] = s[i];
	}
	if (cap > 0)
		out[w] = '\0';
}

void tc_actions_reload(struct tc_actions *a)
{
	if (!a)
		return;
	tam_actions_t *next = NULL;
	struct tam_action_diag_list diags = {0};
	a->error[0] = '\0';
	if (tam_actions_load_default(NULL, &next, &diags) == 0) {
		tam_actions_free(a->set);
		a->set = next;
		char hex[65] = {0};
		tam_actions_sha256_hex(next, hex);
		snprintf(a->hash, sizeof(a->hash), "%.8s", hex);
	} else {
		char raw[640];
		snprintf(raw, sizeof(raw), "cannot load action files");
		for (size_t i = 0; i < diags.count; i++) {
			const struct tam_action_diag *d = &diags.items[i];
			if (d->level != TAM_ACTION_DIAG_ERROR)
				continue;
			snprintf(raw, sizeof(raw), "%s:%u: %s", d->file,
				 (unsigned)d->line, d->message);
			break;
		}
		tc_actions_printable(raw, a->error, sizeof(a->error));
	}
	tam_action_diag_list_free(&diags);
}

const char *tc_actions_error(const struct tc_actions *a)
{
	return (a && a->error[0]) ? a->error : NULL;
}

const char *tc_actions_hash(const struct tc_actions *a)
{
	return a ? a->hash : "";
}

const char *tc_actions_blocked(const struct tam_action_entry *e)
{
	const unsigned char *p = (const unsigned char *)e->text;
	for (size_t i = 0; i < e->text_len; i++) {
		if (p[i] == '\n' || p[i] == '\r')
			return "has a newline";
		if (p[i] < 0x20 || p[i] == 0x7F || is_c1(p + i, e->text_len - i))
			return "has a control character";
	}
	return NULL;
}

static bool eligible(const struct tam_action_entry *e)
{
	if (e->disabled || e->kind != TAM_ACTION_TEXT || !e->text)
		return false;
	for (size_t i = 0; i < NCONTEXTS; i++)
		if (strcmp(e->context, contexts[i]) == 0)
			return true;
	return false;
}

size_t tc_actions_search(const struct tc_actions *a, const char *query,
			 const struct tam_action_entry **out, size_t cap)
{
	size_t n = 0;
	if (!a || !a->set)
		return 0;
	size_t total = tam_actions_count(a->set);
	if (total == 0)
		return 0;
	const struct tam_action_entry **found = calloc(total, sizeof(*found));
	if (!found)
		return 0;
	for (size_t c = 0; c < NCONTEXTS; c++) {
		size_t m = tam_actions_search(a->set, contexts[c], query, found,
					      total);
		for (size_t i = 0; i < m && i < total && n < cap; i++)
			if (eligible(found[i]))
				out[n++] = found[i];
	}
	free(found);
	return n;
}

/* Whether a terminal or console delivers this step as a key of its own. */
static bool step_typable(const struct tam_action_key *k)
{
	tam_keysym_t s = k->keysym;
	bool letter = s >= 'a' && s <= 'z';
	if (k->keycode != 0)
		return false;
	if (k->mods == 0)
		return (s >= 0x20 && s <= 0x7E) || (s >= 0xA0 && s <= 0xFF);
	if (k->mods == TAM_ACTION_MOD_SHIFT)
		return letter;
	if (k->mods == TAM_ACTION_MOD_CTRL)
		return letter && s != 'h' && s != 'i' && s != 'j' && s != 'm';
	if (k->mods == TAM_ACTION_MOD_ALT ||
	    k->mods == (TAM_ACTION_MOD_ALT | TAM_ACTION_MOD_SHIFT))
		return letter || (s >= 0x21 && s <= 0x40);
	return false;
}

bool tc_actions_step(const tam_key_event_t *ev, struct tam_action_key *out)
{
	if (ev->type != TAM_KEY_CHAR)
		return false;
	uint32_t cp = ev->codepoint;
	memset(out, 0, sizeof(*out));
	if (ev->mods & TAM_MOD_CTRL)
		out->mods |= TAM_ACTION_MOD_CTRL;
	if (ev->mods & TAM_MOD_ALT)
		out->mods |= TAM_ACTION_MOD_ALT;
	if (ev->mods & TAM_MOD_SHIFT)
		out->mods |= TAM_ACTION_MOD_SHIFT;
	/* The file format folds A to a; an upper case letter is Shift+a. */
	if (cp >= 'A' && cp <= 'Z') {
		cp += 'a' - 'A';
		if (!(ev->mods & TAM_MOD_CTRL))
			out->mods |= TAM_ACTION_MOD_SHIFT;
	}
	out->keysym = (tam_keysym_t)cp;
	return step_typable(out);
}

static bool same_key(const struct tam_action_key *a,
		     const struct tam_action_key *b)
{
	return a->mods == b->mods && a->keysym == b->keysym &&
	       a->keycode == b->keycode;
}

static bool typable(const struct tam_action_sequence *s)
{
	for (size_t i = 0; i < s->count; i++)
		if (!step_typable(&s->steps[i]))
			return false;
	return true;
}

/* e's first typable sequence starting with the n steps, or NULL. */
static const struct tam_action_sequence *
match(const struct tam_action_entry *e, const struct tam_action_key *steps,
      size_t n)
{
	for (size_t t = 0; t < e->trigger_count; t++) {
		const struct tam_action_trigger *tr = &e->triggers[t];
		if (tr->kind != TAM_ACTION_TRIGGER_SEQUENCE ||
		    tr->sequence.count < n || !typable(&tr->sequence))
			continue;
		size_t i = 0;
		while (i < n && same_key(&tr->sequence.steps[i], &steps[i]))
			i++;
		if (i == n)
			return &tr->sequence;
	}
	return NULL;
}

static bool has_sequence(const struct tam_action_entry *e)
{
	for (size_t t = 0; t < e->trigger_count; t++)
		if (e->triggers[t].kind == TAM_ACTION_TRIGGER_SEQUENCE)
			return true;
	return false;
}

size_t tc_actions_sequence(const struct tc_actions *a,
			   const struct tam_action_key *steps, size_t n,
			   const struct tam_action_entry **out, size_t cap,
			   bool *complete)
{
	size_t found = 0;
	if (complete)
		*complete = false;
	if (!a || !a->set)
		return 0;
	/* Pass 0: typable, by context; pass 1 (at the start): the rest. */
	for (int pass = 0; pass < (n == 0 ? 2 : 1); pass++) {
		for (size_t c = 0; c < NCONTEXTS; c++) {
			for (size_t i = 0; i < tam_actions_count(a->set); i++) {
				const struct tam_action_entry *e =
					tam_actions_get(a->set, i);
				if (!eligible(e) || !has_sequence(e) ||
				    strcmp(e->context, contexts[c]) != 0)
					continue;
				bool ok = match(e, steps, n) != NULL;
				bool want = pass == 0 ? ok
						      : !match(e, steps, 0);
				if (want && found < cap)
					out[found++] = e;
			}
		}
	}
	if (complete && n > 0 && found == 1)
		*complete = match(out[0], steps, n)->count == n;
	return found;
}

bool tc_actions_has_sequences(const struct tc_actions *a)
{
	const struct tam_action_entry *one;
	return tc_actions_sequence(a, NULL, 0, &one, 1, NULL) > 0;
}

static void format_steps(const struct tam_action_sequence *s, size_t from,
			 char *out, size_t cap)
{
	size_t pos = 0;
	out[0] = '\0';
	for (size_t i = from; i < s->count; i++) {
		char key[64];
		if (tam_actions_format_key(&s->steps[i], key, sizeof(key)) < 0)
			continue;
		int w = snprintf(out + pos, cap - pos, "%s%s",
				 pos ? " " : "", key);
		if (w < 0 || (size_t)w >= cap - pos)
			break;
		pos += (size_t)w;
	}
}

void tc_actions_remaining(const struct tam_action_entry *e,
			  const struct tam_action_key *steps, size_t n,
			  char *out, size_t cap)
{
	const struct tam_action_sequence *s = match(e, steps, n);
	if (!s)
		snprintf(out, cap, "use search");
	else if (s->count == n)
		snprintf(out, cap, "Enter");
	else
		format_steps(s, n, out, cap);
}

void tc_actions_trigger_label(const struct tam_action_entry *e, char *out,
			      size_t cap)
{
	snprintf(out, cap, "-");
	if (e->trigger_count == 0)
		return;
	const struct tam_action_trigger *t = &e->triggers[0];
	if (t->kind == TAM_ACTION_TRIGGER_CHORD) {
		char key[64];
		if (tam_actions_format_key(&t->chord, key, sizeof(key)) > 0)
			snprintf(out, cap, "%s", key);
	} else if (t->kind == TAM_ACTION_TRIGGER_SEQUENCE) {
		format_steps(&t->sequence, 0, out, cap);
	} else if (t->kind == TAM_ACTION_TRIGGER_TOKEN) {
		tc_actions_printable(t->token, out, cap);
	}
}
