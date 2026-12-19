# MPW Shell

*Source basis: Starter notes from CSV survey 2026-12-19 (secondary sources); check before acting*

## What it is

- **Era/language:** Classic Mac OS, 1986; halted 2001. Rick
  Meyers, Apple (per the CSV). Implementation language not
  verified (partial).
- **Scope:** The Macintosh Programmer's Workshop worksheet shell:
  a text window where any line is executable in place, command
  output goes to windows or the selection, and menus are bound
  to shell commands — a graphical, csh-flavoured shell.
- **Status:** Dead. **License:** proprietary (partial).

## Ideas worth taking

- **The worksheet: text you can run line by line, in place.**
  consider (PH05, in tam-pane/tam-last terms, not in the core
  shell): a saved, re-runnable transcript is a fine teaching and
  dogfooding surface, and it costs the shell nothing — the file
  is just a script with commentary.
- **Output addressed to a place** (window, selection, file).
  consider (PH05): redirection to named editor buffers is a
  terminal-side convenience; pipes still carry bytes to commands.
- **Menus bound to commands.** adopt in spirit (PH03, done):
  the command menu (0.3.6) is this idea with mnemonic keys
  instead of a mouse.

## Things to avoid

- **A GUI-only shell.** MPW died with its host OS; a shell that
  needs a window manager cannot be `/bin/sh` (PH06) or run on a
  text VT. reject as the core; the terminal owns the shell.
- **Mouse-first command entry.** reject: Fred types; keys and
  completion, not pointing, are the interface (PH03).

## Where to look

- CSV: no public repo found; secondary/paper sources (partial).
