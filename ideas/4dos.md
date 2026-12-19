# 4DOS

*Source basis: Starter notes from CSV survey 2026-12-19 (secondary sources); check before acting*

## What it is

- **Era/language:** MS-DOS/FreeDOS. Rex C. Conn and Tom Rawson,
  JP Software; C and assembly.
- **Scope:** A `COMMAND.COM` replacement: a small resident stub
  that swaps out to disk, with aliases, history and completion,
  `DESCRIPT.ION` per-file description comments, configurable
  executable extensions, and a built-in debugger.
- **Status:** Dead/dormant at 8.00 (2009); the TCC line continues.
  **License:** modified MIT, not OSI-approved (partial, per
  the CSV mirror).

## Ideas worth taking

- **A tiny resident footprint, swapped out when idle.** adopt
  as a discipline (PH06): start-up and idle cost are measured
  against dash (synthesis §9); a shell Fred must keep open all
  day on old hardware may not sprawl.
- **Per-file descriptions (`DESCRIPT.ION`).** consider (PH05,
  outside the core): sidecar metadata beside files is a `tam-*`
  tool idea, never shell state; the shell must not depend on it.
- **Executable-extension search** (run `foo` → `foo.<ext>`).
  reject as a mechanism: PATH search is POSIX and Unix-shaped;
  extension guessing breaks the exec contract `/bin/sh` needs.

## Things to avoid

- **A built-in debugger in the shell.** reject: debugging belongs
  in `set -x` with line numbers (PH02, done), lint mode, and
  external tools; a resident debugger is footprint with no
  POSIX-script constituency.
- **DOS-host assumptions** (one-user, no fork, no pipes worth
  the name). reject: nothing here transfers except the frugality.

## Where to look

- CSV: github.com/dos-core/4dos (mirror as cited; partial).
