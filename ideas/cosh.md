# cosh

*Source basis: CSV survey 2026-12-19, checked against primary repo
README 2026-12-19. Starter notes — not read from source; check
before acting.*

## What it is

- **Language:** Rust (with a compiled core-function library,
  `rt.c…` per README install notes). **License:** BSD-3-Clause per
  CSV (verification "Partial: name secondary" — confirm header before
  code use).
- **Scope:** Linux/macOS/BSD, active 0.4.x. A concatenative (postfix,
  stack-based) shell: commands like `ls`/`ps` are functions returning
  first-class values; a small primitive set (`map`, `grep`, `get`,
  operators) plus JSON/CSV/XML/YAML codecs replaces `find|xargs|grep`,
  `awk`, `cut`, `jq` pipelines.

## Ideas worth taking

- **Few-primitives design pressure.** consider (future, as a design
  check only): cosh shows how far a tiny combinator set stretches;
  tam-clam's answer is already "POSIX builtins + opt-in strict modes"
  (done, PH02/PH04), so borrow the *counting* discipline, not postfix
  syntax.
- **Proper values from builtins** (rows/records, not text). reject for
  the core (synthesis §10): external commands speak bytes; structured
  values would need conversion at every boundary. Our builtins may
  print stable line formats (done where needed).
- **Built-in JSON/CSV/XML codecs.** reject in core: no
  network/data-format runtime in a `/bin/sh` candidate; users pipe to
  `jq`/`awk` (external, POSIX-clean).
- **External-call escape hatch** (`{openssl …}` per element). reject
  the syntax; the need is met by POSIX loops/pipelines (done, PH01).

## Things to avoid

- **Postfix language and Rust runtime.** reject both: POSIX.1-2024
  grammar is non-negotiable; stack notation is unreadable to shell-script
  authors.
- **Longer commands trading flags for combinators.** reject as a goal:
  familiarity for script readers beats primitive count.

## Where to look

- CSV repo: https://github.com/tomhrr/cosh — README (comparisons
  vs sh/bash, primitives), `doc/all.md`.
- Unresolved: primitive list size in practice; how external-command
  failures propagate.
