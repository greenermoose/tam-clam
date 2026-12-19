# Gosh (Gauche)

*Starter notes from CSV survey 2026-12-19. Check against source before acting.*

## What it is

- **BOUNDARY — not a shell.** Gauche is a Scheme scripting engine; `gosh` is
  its REPL/interpreter, with SRFI-22 `main` shebang support.
- **Language:** Scheme; C. **License:** BSD-style (CSV wording; check before reuse).
- **Platform/status:** Linux/macOS/BSD/Windows; active.

## Ideas worth taking

- **Comma commands in a separate namespace:** `,sh` escapes to the shell from
  the REPL without pretending the line is shell. consider (future) — the
  cleanest spelling lesson for a possible Lua-in-tam-clam mode: one prefix,
  visibly not shell, visibly not Lua either.
- **Scripting-engine REPL you can embed and also run files with:** same core,
  two hosts. consider (future) as a shape check for any Lua face.

## Things to avoid

- **Scheme runtime in tam-clam.** reject; C17 + `libtam`, Lua if anything.
- **Comma as a general escape habit.** reject (future) beyond one documented
  prefix; scattered prefixes become unguessable.

## Where to look

- `https://github.com/shirok/Gauche` — REPL comma commands (` ,sh`), docs.
