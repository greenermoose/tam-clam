# PWB shell / Mashey shell

*Source basis: Starter notes from CSV survey 2026-12-19 (secondary sources); check before acting*

## What it is

- **Era/language:** PWB/UNIX, 1975–77; implementation language
  not verified in the CSV (partial). John Mashey, Dick Haight,
  Alan Glasser.
- **Scope:** The Programmer's Workbench shell: internal
  `if`/`switch`/`while`/`onintr`, procedures callable as
  commands, and the path/home variables in early form.
- **Status:** Historical, superseded by the Bourne shell.
  **License:** AT&T proprietary era (partial).

## Ideas worth taking

- **Control flow inside the shell** (`if`/`while` as builtins,
  not external programs). adopt (PH01, done via Bourne): this is
  the step from Thompson's shell to a programming language.
- **Path and home as named shell variables** (`$p`, `$s` —
  ancestors of `PATH` and `HOME`). adopt (PH01, done): co-design
  the search path and the prompt's notion of home with the shell.
- **`onintr`: cleanup on interrupt.** consider (PH05/PH06):
  `trap` covers it in POSIX form; the lesson is that interrupt
  cleanup is a first-class script need, so `trap` must be exact.

## Things to avoid

- **A second, incompatible control language** (`switch` for
  `case`, Mashey `if` forms). Two ways to branch is one too many;
  POSIX forms only. reject.
- **Workbench-only coupling.** Features tied to one vendor's
  timesharing host died with it; keep to what POSIX universalises.

## Where to look

- CSV: no public repo found; Mashey's own account (cited in the
  CSV verification notes).
