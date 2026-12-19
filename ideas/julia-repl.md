# Julia REPL shell mode

*Starter notes from CSV survey 2026-12-19. Check against source before acting.*

## What it is

- **BOUNDARY — not a shell.** A modal REPL inside Julia: `;` enters shell
  mode, `?` help mode, Backspace exits a mode, `ans` holds the last value.
- **Language:** Julia. **License:** not verified (partial — unresolved).
- **Platform/status:** cross-platform; active language (CSV). Principal/repo partial in CSV.

## Ideas worth taking

- **Clean modal switching with a visible prompt, Backspace to exit:** the
  best minimal example of "two languages, one REPL, no guessing." adopt
  (future) as the interaction model *if* tam-clam ever has a Lua mode:
  one prefix key in, Backspace/Esc out, prompt always shows the mode.
- **`ans` — the last result as a named value.** consider (future) for a Lua
  mode (cf. ILua's `_` in `lua-repl.md`); pick one spelling, document it.

## Things to avoid

- **Julia runtime in tam-clam.** reject.
- **Modal surprises in normal shell mode.** reject (PH05/PH06); tam-clam's
  core prompt must stay plain POSIX shell — modes belong to an opt-in face.

## Where to look

- `https://docs.julialang.org/en/v1.11.0-rc3/stdlib/REPL/` (CSV URL; versioned docs).
