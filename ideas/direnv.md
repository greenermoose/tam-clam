# direnv
*Source basis: CSV survey 2026-12-19, checked against primary repo 2026-12-19.*

## What it is

Go plus shell stdlib, MIT (CSV: Partial maintainer history; 2.38.2 reported). Not a shell; a tool that wraps or extends a shell — loads/unloads environment per directory. A `precmd` hook checks for `.envrc` (bash code) in cwd/parents, runs it in a bash subshell if the user has explicitly allowed that exact file (`direnv allow`), and applies exported vars; leaving the dir unloads them. Stdlib helpers like `PATH_add`.

## Ideas worth taking

- **Visible, reversible per-directory state** (`loading`/`unloading` notices, `+FOO` diffs) — **consider (PH05/future)** as a lesson for any tam-clam directory-local setup: show what changed, undo cleanly on leaving.
- **Explicit allow/re-allow trust prompt with file hash** — **adopt the caution (future) if ever**: no auto-execution of directory files; trust is per-file, re-asked on change. This is the only safe shape.
- **`PATH_add`-style safe helpers** (absolute, `$PWD`-anchored) — **consider (PH05)** as documented idioms/`help` examples rather than magic.

## Things to avoid

- **Executing `.envrc` bash from cloned repos on `cd`** — remote-code hook in a `/bin/sh` candidate; breaks PH06 and script determinism (same relative script differs by cwd state). reject as builtin behaviour; at most an opt-in, off-by-default, interactive-only feature — and even then sceptical. **reject for now**.
- **Go binary + subshell per prompt** — cost and dependency. reject as component.
- **Hidden state files (`.direnv/`) in projects** — pollution/guessing hazard. reject.

## Where to look

- https://github.com/direnv/direnv — README, `man/direnv.toml.1.md`, `stdlib.sh`, hook docs.
