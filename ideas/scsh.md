# scsh

*Starter notes from CSV survey 2026-12-19. Check against source before acting.*

## What it is

- **Language:** Scheme (Scheme 48). **License:** BSD-3-Clause (partial — flag unresolved).
- **Scope:** shell notation embedded in Scheme, with a process notation and a POSIX API library.
- **Platform/status:** Unix/Linux/BSD/macOS; historical stable 0.6.7 (2006), git development continues.

## Ideas worth taking

- **Shell notation that expands to a real language:** users write pipelines and
  notation where they mean them, not a second ad-hoc grammar. consider (future);
  the Tamlinux analogue is Lua 5.5, not Scheme — see `lua-repl.md`/`luash.md`.
- **Process objects, not just strings:** a pipeline stage is a value you can
  inspect, redirect, and test. consider (future) as a model for any optional
  Lua face; reject as a replacement for POSIX pipelines in scripts.
- **A POSIX library beside the notation:** naming the OS operations in the
  host language makes shell-out less magical. consider (future).

## Things to avoid

- **Scheme as the shell runtime.** reject. tam-clam is C17 + `libtam` only;
  no Scheme runtime belongs in `/bin/sh` (PH06).
- **Notation that only an insider can debug.** reject (future); any expansion
  must expand to readable, debuggable text.

## Where to look

- `https://github.com/scheme/scsh/` — process notation and library docs.
