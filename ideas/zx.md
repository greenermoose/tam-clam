# zx

*Starter notes from CSV survey 2026-12-19. Check against source before acting.*

## What it is

- **BOUNDARY — not a shell.** A JavaScript tool for writing scripts that run
  shell commands via a `$` template literal. **Language:** TypeScript/JavaScript
  (Node/Bun/Deno). **License:** Apache-2.0.
- **Platform/status:** Linux/macOS/Windows, needs bash/pwsh; active 8.x (CSV).

## Ideas worth taking

- **Escaping by default in interpolation:** values spliced into `$` templates
  are quoted automatically. adopt (future) as a principle for any tam-clam
  quoting helper/`--lint` advice: interpolation should be safe by construction,
  and unsafe splicing should be the linted mistake.
- **Nonzero exit throws:** failure is loud, not a silent string. consider
  (future) for a Lua face only; POSIX scripts keep `$?` semantics (PH06).

## Things to avoid

- **Node runtime in tam-clam.** reject; no Node, no JavaScript runtime.
- **Globals (`$`, `cd`, `fs`…) injected into every script.** reject (future);
  explicit imports/tables beat magic globals.

## Where to look

- `https://github.com/google/zx` — `$` template, escaping, shebang use.
