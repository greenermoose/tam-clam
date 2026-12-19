# Ammonite-Shell

*Source basis: CSV survey 2026-12-19, checked against primary repo
`readme.md` (main) 2026-12-19. Starter notes — not read from source;
check before acting. **BOUNDARY: deprecated, not a shell to adopt**
(CSV).*

## What it is

- **Language:** Scala/JVM. **License:** MIT per CSV.
- **Scope:** JVM on Linux/macOS/Windows. **Deprecated:** the repo
  README now opens with a deprecation notice — scripting functionality
  moved to the Mill build tool, REPL features upstreamed into Scala
  3.8.2+. Historically: typed Scala as shell with a filesystem API and
  REPL/script/library unity (one codebase usable three ways).

## Ideas worth taking

- **REPL = script = library unity.** consider (future) as the
  same separation lesson as `brush.md`/`dune.md`/`schemesh.md`:
  one engine, three frontends. tam-clam's C modules already split
  parser/executor/editor (done, PH01–PH03); no Scala/JVM form is wanted.
- **Typed filesystem API** (paths/globs as values, not strings to
  re-parse). reject in core (synthesis §10): POSIX globs/paths are byte
  strings (done, PH01/PH02); a typed FS API belongs to Lua scripts if
  ever needed.
- **Deprecation done cleanly** (features upstreamed/redirected, README
  says so plainly). adopt as process example: if tam-clam ever retires a
  feature, document the replacement rather than silently breaking scripts.

## Things to avoid

- **JVM runtime and a deprecated dependency.** reject outright:
  C17+libtam only; nothing deprecated belongs near PH06 `/bin/sh` fitness.
- **Big-language-as-shell weight.** reject: Scala's surface is the
  cautionary tale CSV intended ("big-language caution").

## Where to look

- CSV repo: https://github.com/com-lihaoyi/Ammonite — `readme.md`
  (deprecation notice, repo layout: `amm/`, `terminal/`, `readme/`),
  site ammonite.io.
- Unresolved: nothing actionable — historical only unless Fred asks
  for a Scala-typed authoring study (cf. `amber.md`, `cotowali.md`).
