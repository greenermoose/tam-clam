# NGS (Next Generation Shell)

*Source basis: CSV survey 2026-12-19, checked against ngs-lang.org and
the primary GitHub repo page 2026-12-19 (raw README path returned 404
— branch/layout unverified). Starter notes — not read from source;
check before acting.*

## What it is

- **Language:** C with an NGS-written standard library
  (CSV). **License:** GPL-3.0 per CSV.
- **Scope:** Linux/macOS. Language in use for DevOps since 2013
  (site/blog); interactive shell reported WIP (CSV — unresolved, see
  below). Bash-subset syntax for external programs plus a full programming
  language: multimethods (multi-dispatch on argument types), structured
  data, map/filter-style primitives with pattern support, exit codes
  that throw by default, retry/logging helpers, embedded-stdlib footprint.

## Ideas worth taking

- **Ergonomic external-command syntax with output parsing** (process
  objects: kill, exit-code handling, structured capture). consider
  (future) as API design only: POSIX pipelines/redirections (done,
  PH01) plus `$?`/`PIPESTATUS` (done) cover the need without process
  objects in core.
- **Non-zero exit throws (customizable).** adopt the goal (done, PH04)
  as opt-in strict modes; reject making exceptions the only model —
  `set -e` scripts must keep POSIX semantics (PH06).
- **Two syntaxes: command mode vs code mode** (CSV). consider (future)
  via the `schemesh.md` lesson: explicit, scoped switching only; never
  per-line guessing. No hybrid is built.
- **Bundled stdlib instead of per-script reimplementation** (`retry`,
  `log`, `fetch`, pattern-extended `map`/`filter`). reject in core:
  tam-clam ships POSIX builtins only (done, PH02); DevOps helpers belong
  in Lua scripts/external tools.

## Things to avoid

- **Multimethod dispatch as the function model.** reject: POSIX
  functions are single-body (done, PH01); overload-by-type would break
  script readability/audit.
- **GPL-3.0 code dependence without header checks; "shell WIP"
  ambiguity.** reject until resolved: do not cite NGS interactive
  behaviour from CSV alone.

## Where to look

- CSV repo: https://github.com/ngs-lang/ngs — site ngs-lang.org
  (features, stdlib list), man pages `ngslang`/`ngstut`/`ngswhy` at
  ngs-lang.org/doc, wiki use-cases.
- Unresolved: interactive shell status; default branch/README path;
  stdlib size/footprint (CSV tamlinux relevance claim unmeasured here).
