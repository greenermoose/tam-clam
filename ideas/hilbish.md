# Hilbish

*Source basis: CSV survey 2026-12-19, checked against primary repo
README and runner-mode docs 2026-12-19. Starter notes — not read
from source; check before acting. Lua relevance: high — Tamlinux's
scripting language is Lua 5.5.*

## What it is

- **Language:** Go + Lua. **License:** MIT per CSV (verification
  "Partial: handle only" — confirm from repo LICENSE before code use).
- **Scope:** Unix/Linux (Windows support dropped from 2.0). Configured
  and scripted in Lua; "everything else is Lua" apart from interactive
  sh fallback. Two editions: Standard (pure-Go Lua) and Midnight (C
  Lua/LuaJIT bindings); officially Lua 5.4 only.

## Ideas worth taking

- **Lua-configured shell with a documented API** (`hilbish.*`,
  `snail` process library, `bait` events, `commander`, `fs`, `yarn`):
  the closest Lua-first analogue to study. consider (future): any
  tam-clam Lua surface must be PUC Lua 5.5 via libtam conventions,
  opt-in and outside the POSIX core — not Hilbish's Go Lua.
- **Hybrid runner** (`hilbish.runner`): try Lua first, fall back to
  sh (`hybrid`, default), or reverse/`sh`/`lua` modes, plus per-line
  `@runner` modifier and custom runners (e.g. Fennel). consider (future)
  as an *explicit* mode switch only; reject silent try-Lua-then-sh
  fallback — a line that parses in both must not run unpredictably
  in scripts.
- **Midnight edition lesson:** binding the system C Lua lets users
  load C Lua libraries/LuaJIT. consider (future): if we ever embed Lua,
  link real PUC Lua 5.5 and refuse a second Lua dialect; a pure-Lua
  reimplementation would drift from 5.5 semantics.
- **Lua API for completions/abbrs/jobs/hooks** (`hilbish.completions`,
  `hilbish.abbr`, `hilbish.jobs`, signal hooks). consider (PH06/future):
  map onto our `.comp` files, `abbr` (done, PH04) and `precmd`/`preexec`
  (done, PH03) rather than copying names.
- **Timers/notifications modules** (`hilbish.timers`,
  `hilbish.messages`). reject timers: no threads/timers/polling in
  tam-clam core.

## Things to avoid

- **Go runtime and pure-Go Lua.** reject: C17+libtam only; Lua must
  be real Lua 5.5.
- **Lua-only scripting language.** reject: POSIX.1-2024 core runs any
  POSIX script; Lua is Tamlinux's scripting language beside the shell,
  not instead of it.
- **Vi mode** (Hilbish ships one). reject: own mnemonic keys, no
  vi/readline (Fred's decision, PH03).

## Where to look

- CSV repo: https://github.com/sammy-ette/Hilbish — README (editions,
  Lua 5.4), docs: runner mode, `hilbish.runner` API, `snail`/`bait`
  APIs (hilbish.sammyette.party/docs).
- Unresolved: exact MIT header; how `snail` handles job control/signals
  compared with our PH03 job control.
