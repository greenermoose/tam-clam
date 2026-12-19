# Cicada

*Source basis: CSV survey 2026-12-19, checked against primary repo
README 2026-12-19. Starter notes — not read from source; check
before acting.*

## What it is

- **Language:** Rust. **License:** MIT per CSV (verification "Partial:
  name/licence secondary" — confirm LICENSE header before code use).
- **Scope:** Unix/Linux/macOS, active. A deliberately small,
  old-school Bash-like shell and library: pipelines, redirections,
  command substitution, job control, SQLite-backed history. README also
  shows bare arithmetic lines (`1 + 2 * 3`) evaluating directly.

## Ideas worth taking

- **Small-scope discipline / refusing features.** adopt (done, PH01
  onward): tam-clam refuses unbuilt features with a clear error naming
  the plan; Cicada's explicit refusals (CSV) support keeping the surface
  small enough to test fully.
- **Queryable history (SQLite).** reject the storage, consider the query
  (PH05): our append-only history with timestamps/status/dir (done,
  PH03) stays single-write `O_APPEND` with no database dependency;
  fuzzy/prefix search is already in (done, PH03).
- **Bare arithmetic as a command.** reject: POSIX `$((...))` (done,
  PH01) is unambiguous; a bare expression line would collide with
  command names.
- **Shell-as-library.** consider (PH06): our C modules already separate
  parsing/execution; no public embed API until `/bin/sh` fitness (PH06)
  is settled.

## Things to avoid

- **Rust runtime, SQLite dependency.** reject: C17+libtam only;
  no external DB in the shell.
- **Old-school without strict modes.** reject: opt-in strict modes
  (done, PH04) fix known POSIX traps Cicada leaves in place.

## Where to look

- CSV repo: https://github.com/mitnk/cicada — README,
  `docs/history.md`, `docs/jobc.md`, `docs/builtins.md`,
  `docs/completion.md`.
- Unresolved: which Bash features it refuses (CSV claim, README silent);
  history schema/query surface.
