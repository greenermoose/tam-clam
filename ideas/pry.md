# Pry

*Starter notes from CSV survey 2026-12-19. Check against source before acting.*

## What it is

- **BOUNDARY — not a shell.** A Ruby console/debugger.
- **Language:** Ruby. **License:** not verified (partial — unresolved).
- **Platform/status:** cross-platform Ruby; maintained gem, activity partial.
- CSV URL: `http://github.com:443/pry/pry` as seen (unusual form, unverified).

## Ideas worth taking

- **Shell-like commands inside a console, plus a shell mode:** `.cmd` forwards
  a line to the real shell; a prompt switch makes the mode obvious. consider
  (future) — same lesson as IPython/Julia: one visible mode switch beats
  guessing which language a line is in.
- **`cd`/`ls` over live values and scopes:** navigating objects as if they
  were files. reject for tam-clam (PH06); POSIX scripts navigate files, and
  a Lua face should expose values plainly, not as a fake filesystem.

## Things to avoid

- **Ruby runtime in tam-clam.** reject; no Ruby runtime.
- **Unverified licence.** unresolved — no code could be taken in any case.

## Where to look

- `http://github.com:443/pry/pry` (CSV URL as recorded).
