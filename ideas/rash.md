# Rash (Reckless Racket Shell)

*Starter notes from CSV survey 2026-12-19. Check against source before acting.*

## What it is

- **Language:** Racket. **License:** Apache-2.0 OR MIT (partial — variants unresolved).
- **Scope:** shell language, library, and REPL used as `#lang rash`; a Linea
  reader keeps the host language in charge. **Platform:** Unix (Windows less well).
- **Status:** largely stable, maintenance slowed (partial).

## Ideas worth taking

- **Reader keeps the host language in charge:** shell lines are read into the
  host program rather than guessed line-by-line. consider (future) — the
  cautionary shape for any Lua face: one explicit prefix/mode, never per-line guessing.
- **Programs *or* values in a pipeline:** a stage may hold a structured value,
  not only text. consider (future) as pipeline semantics study; reject for
  POSIX scripts, which must stay text pipelines (PH06).

## Things to avoid

- **Racket runtime in the shell.** reject; C17 + `libtam` only, no Racket.
- **Two pipeline element kinds without a clear rule.** reject (future);
  ambiguity is what a bullet-proof shell must not have.

## Where to look

- `https://github.com/willghatch/racket-rash` — `#lang rash`, Linea reader, REPL.
