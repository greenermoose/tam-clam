# brush-core / brush-parser

*Starter notes from CSV survey 2026-12-19. Check against source before acting. This is the library row of the same repo as the brush shell — see `brush.md` (sibling batch owns that file).*

## What it is

- **Language:** Rust. **License:** MIT (CSV; verify per-crate before reuse).
- **Scope:** brush as an embeddable shell core with custom builtins, plus a
  standalone parser producing a serialisable (serde) AST; Bash as test oracle.
- **Platform/status:** Linux/macOS/Windows preview; active, not production-recommended (CSV).
- **Duplicate-repo note:** same repository as `brush.md` — crates `brush-core`/`brush-parser`.

## Ideas worth taking

- **Embeddable core + separate parser crate:** the parser is usable without
  the interpreter, and the interpreter accepts custom builtins. adopt (PH06)
  as an architecture reference for tam-clam: parser/AST first, execution and
  builtins plugged in — feeds `--lint`, `tam-pane`/`tam-last` highlighting.
- **Bash-oracle testing:** run the same scripts through Bash and diff results.
  adopt (done in spirit, PH02: spec tests against dash/bash --posix/mksh/ash);
  keep widening that corpus in PH05/PH06.

## Things to avoid

- **Rust runtime/toolchain weight in tam-clam.** reject; C17 + `libtam` only.
- **"Not production-recommended" as a `/bin/sh` base.** reject (PH06).

## Where to look

- `https://github.com/reubeno/brush` — `brush-core/`, `brush-parser/` crates (same repo as `brush.md`).
