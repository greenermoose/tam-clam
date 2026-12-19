# Janetsh

*Starter notes from CSV survey 2026-12-19. Check against source before acting.*

## What it is

- **Language:** Janet, with a C launcher. **License:** MIT.
- **Scope:** a small embeddable Lisp-like system shell: macros, coroutines,
  C extensions. **Platform:** Linux. **Status:** slowed proof of concept.

## Ideas worth taking

- **Small embeddable language as the shell's host:** Janet's niche is exactly
  Lua's niche in Tamlinux — small, embeddable, C-friendly. consider (future)
  as a comparison point when judging a Lua face (see `lua-repl.md`); we would
  embed Lua 5.5, not Janet.
- **No history by default:** privacy is the default, not a flag. adopt (done,
  PH03) in spirit — tam-clam has `--private` (0.2.1); consider (PH05) whether
  any future Lua mode should also default to no persisted history.

## Things to avoid

- **Janet runtime in tam-clam.** reject; Lua 5.5 is Tamlinux's embedding
  language, and tam-clam itself stays C17 + `libtam`.
- **Macros as the only way to extend.** reject (future); builtins and `.comp`
  files already cover extension without a macro system.

## Where to look

- `https://github.com/andrewchambers/janetsh` — launcher and core.
