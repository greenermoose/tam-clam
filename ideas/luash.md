# luash

*Verified against the primary README (raw.githubusercontent.com/zserge/luash/master/README.md) fetched 2026-12-19. CSV notes a fork claiming Lua 5.1–5.5 support (partial); the fetched README is the original.*

## What it is

- **BOUNDARY — a library, not a shell.** A tiny single-file Lua module:
  every external command becomes a global Lua function via metatables.
- **Language:** Lua (pure, single file `sh.lua`). **License:** MIT (README).
- **Platform/status:** anywhere Lua runs; original old (2015 per CSV).

## Ideas worth taking

- **Metatable command kernel:** `ls('/bin'):grep(x):wc('-l')` — commands are
  functions returning a result value, chained as pipelines. consider (future)
  as the minimal-kernel model for a Lua face in Tamlinux tools; Lua 5.5 is
  our embedding language, so this maps directly.
- **Result objects with `__exitcode`/`__signal` (README names the fields;
  CSV says `__exitcode`/`__signal`):** status is data, not a thrown string.
  adopt (future) for any Lua scripting API we expose; check Lua 5.5's
  `io.close` return conventions before copying the mechanism.
- **`sh.command()` for tricky names and preset args** (`true`, `google-chrome`,
  `git tag`): a clean escape hatch inside the kernel. consider (future).
- **Key-value argument tables** (`{format="long"}` becoming `--format=long`):
  consider (future); useful for generated tam-* commands, with quoting audited.

## Things to avoid

- **No parallel pipelines:** the README admits commands run sequentially,
  inner-first, buffering all output. reject that limitation in anything we
  ship — it breaks streaming, large output, and signal behaviour.
- **Global functions for every command.** reject (future) as a namespace
  design; a Lua face should use a table, not pollute globals.
- **Shelling out with string concatenation as the safety story.** reject;
  argument quoting/exec must be `execv`-style, auditable in C via `libtam`.

## Where to look

- `https://github.com/zserge/luash` — `sh.lua` (whole kernel), README examples.
