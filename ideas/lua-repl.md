# lua-repl (with ILua)

*Verified against the primary README (raw.githubusercontent.com/hoelzro/lua-repl/master/README.md) fetched 2026-12-19. README says Lua 5.1-era; CSV notes a permissive licence (exact form partial/unresolved). ILua detail is from the CSV row, not fetched.*

## What it is

- **BOUNDARY as a shell:** an embeddable Lua REPL written in Lua, plus
  `rep.lua` as an alternative standalone interpreter. Not a POSIX shell.
- **Language:** Lua (5.1 era per README). **Platform:** anywhere Lua runs.
- **Status:** old (2015 per CSV); needs rechecking against Lua 5.5 before any use.

## Ideas worth taking

- **Autoreturn:** an expression entered bare prints its value (`return` is
  inserted, via a plugin). adopt (future) if tam-clam gets a Lua face —
  this is the single most useful REPL idea here; without it a Lua mode feels broken.
- **Expression/statement fallback (ILua, per CSV):** try as expression, then
  as statement. consider (future) with autoreturn; must stay in Lua mode only,
  never guessed in shell mode.
- **Pretty tables and `_` last value (ILua, per CSV):** print nested Lua
  tables readably and keep the last result addressable. consider (future).
- **REPL as a library with plugins and abstracted I/O:** host programs embed
  it in their own event loop. adopt (future) as the shape to copy if embedding
  Lua in tam-clam: our editor stays in C (`libtam`), Lua logic stays replaceable.

## Things to avoid

- **Lua 5.1 code taken on faith in a Lua 5.5 world.** reject until rechecked;
  `linenoise`/`rlwrap` fallbacks and plugin defaults (README: default plugins
  disabled when an rc file exists, 0.8) must be re-audited.
- **A Lua face inside `tam-clam` core by default.** reject (PH06 risk);
  any Lua mode must be opt-in and must not change POSIX script semantics.

## Where to look

- `https://github.com/hoelzro/lua-repl` — `repl/` plugins (`autoreturn`, history, completion), `rep.lua`, `plugins.md`.
