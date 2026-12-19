# TENEX EXEC

*Source basis: Starter notes from CSV survey 2026-12-19 (secondary sources); check before acting*

## What it is

- **Era/language:** 1969 onward on TENEX (PDP-10/TOPS-20);
  implementation language not verified in the CSV (partial).
- **Scope:** The EXEC command interpreter: ESC completion, `?`
  inline help at any point, long command names with ignorable
  noise words, and sub-commands run in inferior forks.
- **Status:** Historical. **License:** not verified (partial).
- **tam-clam lineage:** ancestor of tcsh/zsh completion and of
  every "the prompt can explain itself" feature since.

## Ideas worth taking

- **Completion and help at the cursor, mid-command.** adopt
  (PH03, 0.2.3): `Tab` completion for commands, files, variables
  and users is this idea; `?` help maps to our own mnemonic keys
  and the `help` builtin (0.3.9), not to TENEX's literal keys.
- **Self-describing commands: ask `?` instead of guessing.**
  adopt (PH03/PH05): unknown-command and parse errors should say
  what was expected here, in the synthesis §1/§2 style.
- **Long names, forgiving parsing, noise words.** reject (core
  language): POSIX grammar is fixed; forgiving abbreviation
  belongs in the editor and completion, never in script parsing.

## Things to avoid

- **Inferior-fork sub-command worlds** that hide state changes
  from the parent shell. Scripts must be able to reason about
  what ran; keep one visible process model.
- **Help that needs a network or a database.** Inline help must
  work offline from data shipped with the shell.

## Where to look

- CSV: no public repo found; BBN TENEX report (OCR, partial, per
  the CSV). tcsh inherited the completion half (see `tcsh.md`).
