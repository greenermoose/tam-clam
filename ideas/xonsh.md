# xonsh

*Source basis: upgraded 2026-12-19, verified against the primary README (raw.githubusercontent.com/xonsh/xonsh/main/README.rst) fetched 2026-12-19 — Python 3 superset shell, `$(...)` capture, `@(expr)` interpolation, `$PATH`/env objects, `xontrib` plugins. CSV licence "BSD-2-Clause (partial variants)" — per-file terms unresolved. This replaces the earlier starter note.*

## What it is

- **Language:** Python. **License:** BSD-2-Clause per CSV (partial variants — verify per file before any reuse).
- **Scope:** a Python-based shell: the language is a superset of Python 3 with
  seamless shell commands, structured env objects (`$PATH` as a list), and a
  `xontrib` plugin ecosystem. **Platform:** Linux/macOS/Windows/BSD/Android (CSV/README).
- **Status:** active 0.25.0 (CSV). Not POSIX; will not run `sh` scripts as-is.

## Ideas worth taking

- **Capture spelling `$(...)` returning structured output** consumable by the
  host language (`len($(curl ...))`, `$(@json podman ps ...)` in README):
  consider (future) as spelling study for a Lua face — capture should yield a
  value, not only a string. Reject inside POSIX scripts (PH06).
- **Interpolation spelling `@(expr)` inside shell lines** (`echo @(name)`):
  explicit, greppable, and distinct from `$var`. consider (future) if a Lua
  mode ever needs to splice values into shell lines; one spelling only.
- **Env as typed objects** (`$PATH.append(...)`, `$PATH = [...]`): consider
  (future) for a Lua API (cf. `luash.md`); reject in shell syntax itself.
- **Plugin/contrib loading (`xontrib load ...`):** consider (future) as the
  cautionary scale — our `.comp` files + `help` (done, PH03–PH04) cover the
  need without a plugin runtime.

## Things to avoid

- **Python runtime as the shell.** reject. No Python in tam-clam — start-up,
  memory, and a second language are the opposite of the C17 + `libtam` goals.
- **Guessing per line whether it is Python or shell.** reject (future/PH06);
  ambiguous parsing is exactly what a bullet-proof `/bin/sh` must not do.
  Any future Lua face needs one visible mode/prefix (see `julia-repl.md`, `gosh.md`).
- **Non-POSIX superset grammar as `/bin/sh`.** reject (PH06).

## Where to look

- `https://github.com/xonsh/xonsh` — README.rst examples, `xonsh/` parser (`$(...)`/`@(...)`), `xontrib/` plugins, env objects.
