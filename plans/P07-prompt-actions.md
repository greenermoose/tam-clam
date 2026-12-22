# P07 — Search and insert keyboard actions at the prompt

**Status** — Planned, 2026-12-21. Unscheduled support for
Tamlinux P40. The existing Ctrl+E menu remains usable on its own.

## Goal

Reach named actions on a Linux console or over SSH using one hand.
Insert a text macro into the editable command line without executing it.

## Work and acceptance

1. Project the shared catalog into the existing Ctrl+E menu. Show only
   applicable prompt widgets and eligible text. Use the current machine's
   data. Do not copy a local registry to a remote machine. Keep Tab,
   arrows, Enter, Escape and empty Backspace usable.
2. Offer a separate sequence choice with next keys and no timeout.
   Resolve command IDs through the shell's widget table. Insert selected
   text literally at the cursor as one undoable edit. Reject control
   characters and newlines. Never evaluate, submit or send it to a child.
3. On a real VT and over SSH test search, sequence, undo, cancellation
   and an unavailable action. Verify a literal shell expression stays
   editable, Meta is unnecessary and missing or invalid catalog data
   leaves built-in editing and the command menu intact.

## Dependencies, risks and open points

Use libtam without a compositor, clipboard helper or input daemon.
Terminal encodings collapse some chords. Report unreachable bindings and
offer search. Decide which template features can be edited safely before
advertising them. Do not monitor child input or password prompts.
