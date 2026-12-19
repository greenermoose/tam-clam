# Nushell (Nu)

*Source basis: CSV survey 2026-12-19, checked against primary repo
README 2026-12-19. Upgraded starter notes — not read from source;
check before acting.*

## What it is

- **Language:** Rust. **License:** MIT (CSV; README carries a License
  section).
- **Scope:** Linux/macOS/BSD/Windows; active pre-1.0, design
  "subject to change as it matures" (README). Everything-is-data shell:
  commands pass tables/records/lists, plus a structured third stream;
  producer/filter/consumer pipeline model inspired by PowerShell; plugins
  over JSON-RPC; `@structured` handling for external commands (CSV).

## Ideas worth taking

- **Structured output for our own builtins** (one record per line,
  stable field order). consider (future): a line format like tam-pane's
  IPC, not JSON-in-pipes; `jobs`/`history`/`abbr` output shapes are
  the candidates. Nothing built yet — verify output formats in `src/`
  before claiming.
- **Errors with spans and labels** pointing into the command
  line. adopt (done, PH02) with fish and Oils: file/line/column +
  caret from our parser.
- **Plugin protocol discipline** (plugins as separate processes speaking
  a wire format, CSV JSON-RPC). reject JSON-RPC/network-shaped plugins in
  core: no dynamic modules (existing rule), C17+libtam only; tam-clam's
  extension points are `.comp` files, rc and hooks (done, PH03/PH04).
- **Producer/filter/consumer naming** for pipeline stages. consider
  (future) as documentation vocabulary only; POSIX pipelines already
  compose this way (done, PH01).

## Things to avoid

- **Structured data as the core language.** reject (synthesis §10):
  every external command still speaks bytes; conversion at every boundary
  is cost without POSIX benefit.
- **Pre-1.0 breaking changes.** reject as a model: shell language
  stability outranks feature velocity.
- **Rust runtime/binary weight.** reject: C17+libtam only.

## Where to look

- CSV repo: https://github.com/nushell/nushell — README (philosophy,
  pipelines, plugins), Nushell book (nushell.sh/book), `crates/nu-*`
  (parser/engine/protocol splits worth a skim).
- No local clone read for this note.
