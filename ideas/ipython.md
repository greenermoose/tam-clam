# IPython

*Starter notes from CSV survey 2026-12-19. Check against source before acting.*

## What it is

- **BOUNDARY — not a shell.** A Python REPL. **Language:** Python.
  **License:** BSD 3-Clause. **Platform:** cross-platform. **Status:** active (9.x docs).
- CSV repo URL is a docs `.rst.txt` source, not a clean repo URL — unverified as a clone URL.

## Ideas worth taking

- **One explicit escape prefix for the other world:** `!cmd` runs a shell
  command from the REPL, and only there. consider (future) inverted: if
  tam-clam ever grows a Lua mode, give shell↔Lua one explicit prefix (see
  `lua-repl.md`, `julia-repl.md`), never per-line guessing.
- **Capture and interpolation spellings:** `!!`, `%magic`, `{var}`-style
  interpolation in shell escapes. consider (future) as spelling study only.
- **`cd` stack and aliases as REPL conveniences.** reject for tam-clam core
  (PH03 done: our editor/history cover the interactive need; `cd` stack is
  not POSIX script behaviour).

## Things to avoid

- **Python runtime in the shell/toolchain.** reject. No Python in tam-clam —
  not as runtime, not for tests or helpers (Plan 68).
- **Magics as hidden global state.** reject (future); modes must be visible
  in the prompt.

## Where to look

- `https://ipython.readthedocs.io/en/stable/_sources/interactive/tutorial.rst.txt` (CSV URL; docs source).
