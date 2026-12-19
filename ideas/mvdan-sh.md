# mvdan/sh

*Verified against the primary README (raw.githubusercontent.com/mvdan/sh/master/README.md) fetched 2026-12-19: parser/formatter/interpreter for POSIX/Bash/Zsh/mksh, `shfmt --to-json`/`--from-json`, `syntax/typedjson` schema, controlled exec/FS in the interpreter API, and stated caveats (assoc-array quoting, arithmetic parsed before expansion).*

## What it is

- **Language:** Go. **License:** BSD-3-Clause (CSV; README itself defers to repo files — verify before reuse).
- **Scope:** shell parser (`syntax`), formatter (`shfmt`), and interpreter
  (`interp`) with a controllable execution/filesystem surface. **Platform:** cross-platform/WASM.
- **Status:** active (CSV).

## Ideas worth taking

- **JSON AST schema (`typedjson`, `schema.json`/`schema.cue`) with round-trip:**
  shell → JSON → shell as a public contract. consider (PH06) as the schema
  reference if `tam-clam --lint` or `tam-last` ever exports an AST; our C AST
  stays internal.
- **`shfmt` formatter from the real parser** (`syntax/canonical.sh` style):
  consider (PH06) — a formatter is the harshest parser test; a future
  `tam-clam --format` would reuse our parser exactly as highlighting does (done, PH03).
- **Controlled interpreter (custom exec/file opening, in-browser use):**
  consider (future) as the model for sandboxable test execution of scripts.

## Things to avoid

- **Go runtime in tam-clam or its tests.** reject; no Go in the product.
- **Its documented semantic differences copied blindly** (arithmetic expansion
  timing, assoc-index quoting caveats in README). reject (PH06); POSIX.1-2024
  and our dash/bash-oracle tests (PH02, done) decide correctness.

## Where to look

- `https://github.com/mvdan/sh` — `syntax/` (+`typedjson/schema.json`), `cmd/shfmt/`, `interp/`, `shell/`.
