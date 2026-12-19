# ReShell

*Source basis: CSV survey 2026-12-19, checked against primary repo
README 2026-12-19 (CSV verification: "primary README not directly read"
— now read at README level only). Starter notes — not read from
source; check before acting.*

## What it is

- **Language:** Rust. **License:** Apache-2.0 per CSV, marked
  "(partial)" — **unresolved**: confirm LICENSE before code use.
- **Scope:** Linux/Windows, under heavy development with breaking
  changes warned in the README. Own imperative language: value-returning
  functions, lambdas, optional typechecking, nested arrays, try/catch,
  `let`/`mut`; strings always valid UTF-8 (README states non-UTF-8
  filenames may be impossible). Single binary, zero deps claim; crate
  split `parser`/`checker`/`runtime`/`builtins`/`repl`.

## Ideas worth taking

- **Structured diagnostics / pretty errors** with checker-collected data
  accelerating runtime. adopt the idea (done, PH02): file/line/column +
  caret from our own parser; a separate checker pass is what `--lint`
  (done, PH02 0.1.5) already is.
- **Crate/module split: parser → checker → runtime → builtins →
  repl.** consider (PH06): mirrors our C module boundaries; useful if a
  formatter or Lua frontend ever needs the parser alone (cf. `brush.md`).
- **Optional/ahead-of-time typechecking** (contrast with NuShell
  noted in README). reject for core: POSIX has no types; strict modes
  (done, PH04) are the opt-in safety layer. UTF-8-only strings reject
  outright — POSIX filenames are bytes.
- **Value functions/lambdas/try-catch.** reject in core language:
  functions return via stdout/status (done, PH01); see `elvish.md`.

## Things to avoid

- **Rust runtime, breaking-change churn, UTF-8-only strings.** reject
  all: C17+libtam, stable language, byte-stream core.

## Where to look

- CSV repo: https://github.com/ClementNerma/ReShell —
  README (limitations, crate list), `docs/Tutorial.md`,
  `crates/parser|checker|runtime|builtins|repl`.
- Unresolved: licence file; diagnostics format details; performance
  claims unmeasured here.
