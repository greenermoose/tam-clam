# wisp

*Source basis: CSV survey 2026-12-19, checked against primary repo
README 2026-12-19 (master branch; CSV "primary README not opened" now
resolved at README level). Starter notes — not read from source;
check before acting. Lua relevance: highest of the Modern set —
tiny core + embedded Lua, but Lua 5.4/C++17, not our Lua 5.5/C17.*

## What it is

- **Language:** C++17 with embedded Lua 5.4 (release binaries link
  Lua statically). **License:** MIT per CSV, marked "(partial)" —
  **unresolved**: confirm LICENSE before code use. CSV also flags
  the project as young/AI-assisted; treat performance/size claims as
  unbenchmarked.
- **Scope:** Linux/macOS, new and small (3.2.0 announced 2026-11-28
  per CSV). Job control, completion, autosuggest, globbing, reverse
  history search. Lua replaces bash scripting/config: any global in
  `~/.config/wisp/init.lua` becomes a command; **no shell `if`/`while`**
  — control flow is Lua's; Lua functions piped into Lua functions
  run in-process passing real Lua tables, rendered as aligned tables
  in a terminal and converted to `key=value` lines at external
  commands/files. README claims ~3,670 lines C++17 / ~420K stripped
  (unverified here).

## Ideas worth taking

- **Lua globals become commands.** consider (future): the simplest
  possible Lua-shell binding — no API boilerplate. For tam-clam this
  argues for, at most, an opt-in interactive Lua hook layer (future) with
  PUC Lua 5.5 semantics, never replacing POSIX command search in scripts.
- **In-process table pipelines with a byte boundary.** reject the
  pipeline type (synthesis §10), adopt the boundary honesty: wisp only
  converts to text when leaving Lua — tam-clam's core is text/bytes
  everywhere, so no conversion exists to get wrong.
- **Small prelude** (`files`, `procs`, `where`, `sort_by`,
  `cols`, `take`, `skip`, `count`, `lines`, `from_json`, `to_json`,
  `from_csv`). reject in core: JSON/CSV codecs and process tables
  belong to external tools/Lua scripts Tamlinux already has (Lua is
  our scripting language).
- **Tiny core discipline** (one small C++ file set + embedded
  Lua). consider (future) as scale evidence: a Lua-embedded shell can
  stay small; validate any such claim by building, not by README numbers.

## Things to avoid

- **C++17, Lua 5.4, static third-party Lua risks, AI-assisted/new-code
  caution.** reject as dependencies: C17+libtam and system Lua 5.5
  conventions only; nothing is adopted from wisp without source reading.
- **No shell control structures.** reject for tam-clam: POSIX
  `if`/`while`/`for` (done, PH01) are the compatibility contract.

## Where to look

- CSV repo: https://github.com/Hinikaa/wisp — README (prelude,
  table→`key=value` conversion, build), `CHANGELOG.md`, site
  wisp-shell.pages.dev.
- Unresolved: licence file; Lua 5.4→5.5 differences that matter;
  actual line/binary size; job-control edge cases.
