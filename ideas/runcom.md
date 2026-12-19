# RUNCOM

*Source basis: Starter notes from CSV survey 2026-12-19 (secondary sources); check before acting*

## What it is

- **Era/language:** c.1963 on CTSS (IBM 7090/7094); implementation
  language not verified in the CSV (partial).
- **Scope:** Louis Pouzin's facility for running a named file of
  commands as if typed, with argument substitution. Non-interactive.
- **Status:** Historical/dead. **License:** not verified (partial).
- **tam-clam lineage:** the founding "a script file is a command"
  idea, and the source of the `runcom` → `.rc` naming that later
  shells inherited (see `rc.md`).

## Ideas worth taking

- **A script file is a command.** The same text runs at the prompt
  and from a file, with parameters substituted. adopt (PH01, done):
  it is the reason `tam-clam script.sh` and `-c` share one parser.
- **Argument substitution into a stored command text.** consider
  (PH05): the ancestor of functions and of our own `~/.rc` loading;
  keep it as plain parameter expansion, never text re-parsing.

## Things to avoid

- **Textual substitution without quoting.** Substituting raw text
  into a command string is injection-prone; POSIX quoting and
  list-of-parts words (synthesis §1) exist to fix exactly this.
  reject the mechanism, keep the idea.
- **A separate non-interactive language.** One language for prompt
  and file, or the two drift apart. reject.

## Where to look

- CSV: no public repo found. Pouzin's own account (cited in the CSV
  verification notes) and CTSS histories via the Multics history
  site in `multics.md`.
