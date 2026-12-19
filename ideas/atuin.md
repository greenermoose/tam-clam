# Atuin
*Source basis: CSV survey 2026-12-19, checked against primary repo 2026-12-19.*

## What it is

Rust, MIT (CSV: Partial founder). Not a shell; a tool that wraps or extends a shell — a history database plus `Ctrl+R` search UI, hooked via `preexec`/`precmd`-style shell integration (`atuin init`). Stores SQLite records (time, duration, exit code, cwd, host, session) locally, optional end-to-end-encrypted sync. Agent Threads/MCP is a newer layer (CSV notes AI-category overlap).

## Ideas worth taking

- **History as structured context, not lines** — time/duration/exit/cwd/host per record makes search explainable. **consider (PH05)**: tam-clam 0.2.1 already appends timestamps; adding duration/exit/cwd fields to its own append-only records needs no DB.
- **`Ctrl+R` filters by directory/exit/host, offline by default** — **adopt the filtering idea (PH05/future)** in tam-clam's Ctrl+F search (0.2.1), against its own history file.
- **Secret redaction filters before storing** — **consider (future)**: a local, visible denylist pattern list, applied at append time; never network.
- **Keep the plain history file readable without the tool** — Atuin keeps local DB beside; tam-clam's single append-only file already satisfies this. **done (PH03, 0.2.1)** in spirit.

## Things to avoid

- **SQLite dependency and a Rust binary per command** (`PROMPT_COMMAND` hook) — violates libc+libtam-only. reject as component; lesson is record shape only.
- **Cloud sync / accounts / MCP agent server** — network, background service, attack surface. reject outright.
- **Capturing command output into history** — privacy and size hazard. reject.

## Where to look

- https://github.com/atuinsh/atuin — README/dosc.atuin.sh; `atuin init`, history schema, sync docs. CSV Partial founder — verify before citing people.
