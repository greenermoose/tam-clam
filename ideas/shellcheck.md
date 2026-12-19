# ShellCheck parser library

*Verified against the primary README (raw.githubusercontent.com/koalaman/shellcheck/master/README.md) fetched 2026-12-19: GPLv3, warnings for bash/sh, goals (beginner syntax clarity, intermediate semantic pitfalls, advanced corner cases), GCC-style output for editors. Parsec/CFG/dataflow detail is from the CSV row.*

## What it is

- **Language:** Haskell. **License:** GPL-3.0 (README calls it a GPLv3 tool; exact or-later terms — check before reuse).
- **Scope:** a static analyser for shell scripts: parser, AST, control/dataflow
  checks, diagnostics with suggested fixes. Executes nothing.
- **Platform/status:** Linux/macOS/Windows; active (CSV).

## Ideas worth taking

- **Lint as a first-class product with layered goals:** beginner syntax,
  intermediate semantics, advanced corner cases — each with a clear message,
  a caret, and a fix suggestion. adopt (done in foundation, PH02 `--lint`
  0.1.5); consider (PH05) widening our checks using ShellCheck's gallery as a
  test corpus of bad code (run it over Tamlinux scripts, not as a dependency).
- **Editor/CI integration shapes:** GCC-style output, exit-code contract,
  per-line directives. consider (PH05) for `tam-clam --lint` output parity.
- **Dataflow-aware checks** (CSV): consider (PH06) only where a check is
  cheap and certain; never guessy diagnostics in a `/bin/sh` tool.

## Things to avoid

- **Haskell runtime/dependency in tam-clam.** reject; C17 + `libtam` only.
  ShellCheck is an external oracle for our test corpus, not a library we link.
- **Copying diagnostics text wholesale.** reject until licence terms are
  verified per-file; write our own messages.

## Where to look

- `https://github.com/koalaman/shellcheck` — `src/Checker.hs`, `src/Analytics.hs`, `src/Parser.hs`, README gallery of bad code.
