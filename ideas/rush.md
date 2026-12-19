# Rush

*Starter notes from CSV survey 2026-12-19. Check against source before acting.*

## What it is

- **Language:** Ruby. **License:** MIT.
- **Scope:** a pure-Ruby shell and library modelling files and processes as
  objects, uniformly local and remote. **Platform:** Unix.
- **Status:** original unmaintained; a fork exists (CSV).

## Ideas worth taking

- **Objects for files/processes:** `ls` results you can filter as values.
  consider (future) as study for a Lua face (structured results, e.g. via
  `luash.md`); reject inside POSIX scripts, where text pipelines are the contract.
- **Library first, REPL second:** the same core drives interactive and
  scripted use. adopt (PH06) as a design check — tam-clam's parser/executor
  should stay usable from `--lint` and tests without the line editor.

## Things to avoid

- **Pure host-language syntax as the shell language.** reject; a shell whose
  syntax is just Ruby is not a shell Fred can hand to system scripts (PH06).
- **Ruby runtime, and an unmaintained upstream.** reject both.

## Where to look

- `https://github.com/adamwiggins/rush` — object model and library use.
