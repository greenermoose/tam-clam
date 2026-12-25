# P07 — Search and insert keyboard actions at the prompt

**Status** — KB15 done 2026-12-24, 0.5.0. No further slice here.
The existing Ctrl+E menu remains usable on its own.

## Goal

Reach named actions on a Linux console or over SSH using one hand.
Insert a text macro into the command line without running it.

## Design

- Read this machine's action files through libtam. Do not copy them to a
  remote machine.
- Show only prompt commands and eligible text. Keep Tab, arrows, Enter,
  Escape and empty Backspace as they are.
- Terminals merge some chords. Say when a binding cannot be reached and
  offer search instead. Meta is never needed.
- Do not watch child input or password prompts.

## Slices

One prompt does one slice. Take the first `todo` slice whose needs are done.
The [slice
order](https://github.com/greenermoose/tamlinux/blob/dev/plans/P40-keyboard-actions.md#slice-order)
covers the other repositories. If other work has taken a version, use the
next free one and keep the KB number.

### KB15 — Search and insert actions at the prompt (0.5.0)

- **Status:** done 2026-12-24, 0.5.0
- **Who:** agent
- **Needs:** KB08, KB12
- **Claim:** src/edit/, keys/, tests/, Makefile
- **Do:** Add eligible text actions and sequences to the Ctrl+E menu from
  this machine's file. Insert literally at the cursor as one undo step.
  Refuse control characters and newlines. Never run, submit or pass text to
  a child. A missing or bad file leaves the menu as it is today.
- **Check:** make test, with PTY cases under TERM=linux and a normal
  terminal.
- **Done when:** A signature and a literal $(command) land in the line
  unexecuted, and undo removes each in one step. Tab, arrows, Enter, Escape
  and empty Backspace work as before. No desktop is needed.

## Dependencies, risks and open points

Uses libtam without a compositor, clipboard helper or input daemon.
Templates with fields wait until KB23 shows which can be edited safely.
