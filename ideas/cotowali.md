# cotowali

*Source basis: CSV survey 2026-12-19, checked against primary repo
README 2026-12-19. Starter notes — not read from source; check
before acting. **BOUNDARY: not a shell — a transpiler** (CSV).*

## What it is

- **Language:** V. **License:** MPL-2.0 (README badge; CSV agrees).
- **Scope:** output runs on any POSIX sh; no interpreter. A statically
  typed scripting language (simple type system, typed pipelines with
  `|>` and `yield`, `@command` call syntax) that transpiles to fully
  POSIX-compliant shell. Status: **archived** (CSV).

## Ideas worth taking

- **Typed pipelines that disappear into POSIX sh.** consider (future,
  outside tam-clam): the strongest form of the `amber.md` idea —
  typed authoring for bootstrap/install scripts whose artifact runs on
  the smallest `sh`, including tam-clam-as-`/bin/sh` (PH06). Archived
  status means: borrow the concept, never depend on the tool.
- **Explicit typed-pipe syntax in the source language** (`fn ...int |>
  sum() |> int`). reject importing syntax into tam-clam: POSIX pipes
  (done, PH01) are byte streams; typing is the transpiler's job, not
  the shell's.
- **POSIX-only output as the contract.** adopt (done): POSIX.1-2024
  exactness is tam-clam's core promise (PH01–PH02); cotowali validates
  targeting the lowest common denominator deliberately.

## Things to avoid

- **V toolchain + archived project as a dependency.** reject: no new
  compiler in Tamlinux's critical path; Lua 5.5 already covers Tamlinux
  scripting needs.
- **Any runtime expectation.** reject: transpiler output must be
  auditable plain sh (our `--lint` applies, done PH02).

## Where to look

- CSV repo: https://github.com/cotowali/cotowali — README (concepts,
  `@command`, typed-pipe examples), `examples/`, `docs/development.md`;
  site cotowali.org.
- Unresolved: archive date/reason; type-system limits (not needed
  unless Fred revives the idea).
