# C shell (csh origins)

*Source basis: Starter notes from CSV survey 2026-12-19 (secondary sources); check before acting*

## What it is

- **Era/language:** 2BSD/BSD, late 1970s. Bill Joy, with Ubell,
  Allman, O'Brien and Kulp (per the CSV). C.
- **Scope:** C-like syntax with the interactive gifts of its era:
  history (`!`), aliases, tilde expansion, job control, directory
  stack, command hashing. TENEX-style completion arrived later
  via tcsh (see `tcsh.md`).
- **Status:** Historical; tcsh is the living descendant.
  **License:** BSD Regents (partial clauses, per the CSV).

## Ideas worth taking

- **History expansion and aliases as interactive-only gifts.**
  adopt (PH03, done): `!!`/`!$` and aliases serve the typist;
  scripts must never depend on either (see `tcsh.md`).
- **Job control and the directory stack.** adopt `fg`/`bg`/`jobs`
  (PH03, done); consider (PH05) a directory jump list in the
  editor, synthesis §5 — the stack's useful half, without its
  script-visible `pushd` grammar colonising the language.
- **Command hashing.** adopt in spirit (PH02, done): cache PATH
  lookups, invalidate cheaply; hashing is an optimisation, never
  semantics a script can observe.

## Things to avoid

- **The csh language for scripts.** Irregular grammar, weak
  error handling, settings that silently change meaning —
  Christiansen's "Considered Harmful" remains the verdict, and
  synthesis §10 records ours. reject (already rejected).
- **Interactive features leaking into the language core** so a
  script reads your history file. reject; interactive means the
  editor and history, off in scripts.

## Where to look

- CSV: https://github.com/NetBSD/src (the `bin/csh` subtree).
  Interactive-only comparison: `tcsh.md`.
