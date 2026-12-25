/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Shared keyboard actions at the prompt (plans/P07-prompt-actions.md): the
 * eligible text entries of this machine's action files, for the Ctrl+E menu.
 * Nothing here runs, submits or passes text anywhere. */
#ifndef TAM_CLAM_ACTIONS_H
#define TAM_CLAM_ACTIONS_H

#include <stdbool.h>
#include <stddef.h>

#include <tam_actions.h>
#include <tam_key.h>

struct tc_actions;

struct tc_actions *tc_actions_new(void);
void tc_actions_free(struct tc_actions *a);

/* Read the files again. A bad file keeps the last good set and sets the
 * error that tc_actions_error() returns. */
void tc_actions_reload(struct tc_actions *a);
const char *tc_actions_error(const struct tc_actions *a); /* NULL if none */
/* First eight hex digits of the loaded files' hash, "" before a load. */
const char *tc_actions_hash(const struct tc_actions *a);

/* Why this text cannot go into the command line, or NULL if it can. */
const char *tc_actions_blocked(const struct tam_action_entry *e);

/* Enabled text entries of the editor and prompt contexts whose title, ID
 * or trigger contains query. Returns how many were stored in out. */
size_t tc_actions_search(const struct tc_actions *a, const char *query,
			 const struct tam_action_entry **out, size_t cap);
bool tc_actions_has_sequences(const struct tc_actions *a);

/* The sequence step a key press stands for. False if it stands for none. */
bool tc_actions_step(const tam_key_event_t *ev, struct tam_action_key *out);

/* Entries with a sequence that starts with steps[0..n) and can be typed
 * here. With n == 0 also those that cannot, after the others. *complete is
 * set when the only entry stored has been typed in full. */
size_t tc_actions_sequence(const struct tc_actions *a,
			   const struct tam_action_key *steps, size_t n,
			   const struct tam_action_entry **out, size_t cap,
			   bool *complete);

/* The keys still to type for e after n steps ("s", "m s"), or "use search"
 * when this terminal cannot send them. */
void tc_actions_remaining(const struct tam_action_entry *e,
			  const struct tam_action_key *steps, size_t n,
			  char *out, size_t cap);
/* A short name for e's first trigger, "-" if it has none. */
void tc_actions_trigger_label(const struct tam_action_entry *e, char *out,
			      size_t cap);
/* Copy s to out without control characters (C0, DEL, C1). */
void tc_actions_printable(const char *s, char *out, size_t cap);

#endif
