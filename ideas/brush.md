# brush

*Source basis: CSV survey 2026-12-19, checked against primary repo
README 2026-12-19. Starter notes — not read from source; check
before acting.*

## What it is

- **Language:** Rust. **License:** MIT (README badge and LICENSE).
- **Scope:** Linux/macOS/WSL; functional daily driver, explicitly not
  production-recommended. Bash/POSIX-compatible shell plus embeddable
  `brush-core` (tested Bash semantics, custom builtins) and standalone
  `brush-parser` (source → syntax tree, used by other projects).

## Ideas worth taking

- **Compatibility oracle tests against Bash** (README: 3,600+ cases in
  `brush-shell/tests/cases`). adopt (done, PH02): our spec suite runs
  against dash/bash --posix/mksh/ash and records differences (Oils'
  model); brush independently confirms the approach at larger scale
  — do not copy its claimed counts as our coverage.
- **Embeddable core split** (`brush-core` vs shell vs
  `brush-parser`). consider (PH06): tam-clam already separates
  parser/executor modules in C; a stable parser-only surface would
  help `--lint` (done, PH02) and a future formatter, without adopting
  Rust crates.
- **Bashrc/alias/function/completion compatibility** so existing config
  loads unchanged. adopt in spirit (done, PH03/PH04): `.comp` files and rc
  loading (`~/.rc`, `help`, PH04) favour reuse over a new config dialect.
- **Highlighting + history suggestions in a POSIX-compatible shell.**
  adopt (done, PH03 0.2.4); brush shows the modern layer need not
  require a new language.

## Things to avoid

- **Rust runtime.** reject: C17+libtam only, for old hardware and
  `/bin/sh` fitness (PH06).
- **Treating "not production-recommended" code as a reference
  implementation.** reject: oracle *method* yes, brush *code* no (and
  Rust→C translation would be a rewrite anyway).

## Where to look

- CSV repo: https://github.com/reubeno/brush — README (core/parser
  split, oracle tests), `brush-shell/tests/cases/`, `brush-core`,
  `brush-parser` crates, compatibility page at brush.sh.
- Unresolved: POSIX edition targeted vs our POSIX.1-2024; how oracle
  failures are triaged.
