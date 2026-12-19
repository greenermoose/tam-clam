# Thompson shell

*Source basis: Starter notes from CSV survey 2026-12-19 (secondary sources); check before acting*

## What it is

- **Era/language:** Unix V1–V6 (PDP-7 assembly originally, C by
  V4–V6); through V6, 1975.
- **Scope:** Ken Thompson's first Unix shell: minimal builtins,
  redirection, pipes and background jobs in the shell; `if`,
  `goto` and globbing pushed out to external programs. A `goto`
  implementation even sought through the script file.
- **Status:** Historical. **License:** Ancient Unix (BSD-style/
  Caldera 2002) per the CSV; archive, not an upstream repo.

## Ideas worth taking

- **Minimal core, external helpers.** adopt (PH01, done): the
  shell does pipes, redirection and expansion; jobs like glob
  patterns and tests stay ordinary programs speaking bytes.
- **Pipes/redirection/background as shell primitives.** adopt
  (PH01/PH02, done): these three survived every later shell
  because they are the irreducible set.
- **Small enough to hold in the head.** adopt as a discipline
  (always): if a feature needs a manual chapter, it is probably
  an external command, not a builtin.

## Things to avoid

- **`goto` through seekable script files.** Requires scripts to
  be seekable files on disk; breaks stdin, pipes and `-c` alike.
  reject, permanently.
- **Outsourcing control flow to externals** (`if` as a program).
  Fork-per-condition is slow, and exit-status games replace
  readable structure. reject; Bourne fixed this (see `bourne.md`).

## Where to look

- CSV: https://v6sh.org/ (archive). Compare `bourne.md` for what
  the V7 shell kept and what it deliberately replaced.
