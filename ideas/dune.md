# dune

*Source basis: CSV survey 2026-12-19, checked against primary repo
README 2026-12-19. Starter notes — not read from source; check
before acting.*

## What it is

- **Language:** Rust. **License:** MIT per CSV, flagged "partial
  discrepancy" in verification — **unresolved**: confirm LICENSE
  before any code use. Name collides with OCaml's dune; disambiguate
  by repo URL in all notes.
- **Scope:** Unix; early, author's daily driver. Bash+Lisp-flavoured
  hybrid: a standalone interpreter core deliberately holding almost
  no user-facing function, with a replaceable frontend/prelude
  (`.dune-prelude`), customizable REPL (`prompt`, `incomplete_prompt`,
  `report` overloadable), widgets, macros/quoting, operator overloading.

## Ideas worth taking

- **Interpreter/frontend separation.** consider (PH06): the durable
  lesson is architectural — keep the POSIX engine (done, PH01–PH04)
  independent of the line editor (PH03) so the editor, `--lint` and
  any future Lua frontend can be swapped without touching semantics.
- **Replaceable Lua frontend analogue** (CSV tamlinux
  relevance). consider (future): if Tamlinux ever wants a Lua-configured
  interactive layer, dune's "core holds no behaviour, prelude defines
  it" is the shape to study — with real Lua 5.5 (see `hilbish.md`,
  `wisp.md`), not dune's Rust-hosted Lisp.
- **Overloadable `prompt`/`report` hooks.** adopt in spirit (done,
  PH03): `PS1` escapes, right prompt, `precmd`/`preexec` already
  customize prompt/output without a macro system.
- **Macros/quoting/operator overloading.** reject: no metaprogramming in
  the POSIX core; it would break the parse-once, script-equals-interactive
  rule.

## Things to avoid

- **Rust runtime, licence discrepancy, early-stage instability.**
  reject (licence) and reject as a runtime; study the split only.
- **"Fun/cozy" above correctness.** reject as priority: PH05 dogfooding
  and PH06 `/bin/sh` fitness come first.

## Where to look

- CSV repo: https://github.com/adam-mcdaniel/dune — README (prelude,
  REPL overload table, metaprogramming), `.dune-prelude` example in
  repo root.
- Unresolved: actual LICENSE file; how much of the "standalone
  interpreter" claim survives in code.
