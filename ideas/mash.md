# Mash

*Source basis: CSV survey 2026-12-19, checked against primary repo
README (master) 2026-12-19. Starter notes — not read from source;
check before acting.*

## What it is

- **Language:** Scala (sbt/JDK 17 per README) with a Rust port in
  progress (CSV "partial" — README confirms a Rust port built via
  Nix flake). **License:** MIT per CSV.
- **Scope:** Linux/macOS; experimental pre-alpha. An object shell:
  pipes carry objects, member access vectorises over collections,
  completions are type-inferred *before* execution. Two modes, Mash
  (expression) and Mish (command) per CSV.

## Ideas worth taking

- **Pre-execution, type-aware completion** (complete against inferred
  types). consider (future): tam-clam completion is parser-based (done,
  PH03); inferring value types for completion would need structured
  values we reject in core — files/commands/variables completion
  already covers the useful cases.
- **Command-vs-expression mode split.** consider (future) only as
  the explicit-mode lesson (cf. `schemesh.md`, `hilbish.md`): if a Lua
  mode ever exists, it must be visibly distinct, never fuzzy per-line
  guessing. Mish/Mash naming itself: reject.
- **Member vectorisation** (`obj.field` over a pipe of objects). reject:
  no object pipes (synthesis §10); POSIX `awk`/loops (done, PH01)
  cover byte-stream shaping.

## Things to avoid

- **JVM/Scala runtime (and a half-finished Rust port besides).** reject:
  C17+libtam only; a port-in-progress doubles the surface to audit.
- **Pre-alpha instability as a daily shell.** reject.

## Where to look

- CSV repo: https://github.com/mdr/mash — README (Scala build,
  Nix Rust port), site mash-shell.org (try-in-browser page).
- Unresolved: Rust port parity/status; Mish mode rules in detail.
