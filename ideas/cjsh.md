# cjsh

*Source basis: CSV survey 2026-12-19, checked against primary repo
README 2026-12-19. Starter notes — not read from source; check
before acting. CSV's `--posix/--minimal/--secure` mode claims were
not confirmed in the README fetched (only `--secure` boundary note
appears) — treat modes as unresolved below.*

## What it is

- **Language:** C++ and C. **License:** MIT (README header/copyright
  Caden Finley 2026, plus THIRD_PARTY_NOTICES for vendored code).
- **Scope:** Linux/macOS/WSL, active rapid development ("prefer
  tagged releases"). POSIX-first scripting with a modern interactive
  layer in one vendored binary: described completions, highlighting +
  live diagnostics, multiline editing, fuzzy history search with exit
  status, abbreviations/inline hints, command palette (`Alt+P`/`F1`),
  prompt styling, and an AI agent mode. No Python in the shell itself
  (Python 3 only for parts of its test suite).

## Ideas worth taking

- **Live diagnostics in a status line** (syntax errors/unknown
  commands before Enter). consider (PH05): highlighting (done, PH03)
  colours errors; a bounded one-line diagnostic under the prompt is
  not confirmed built in `src/edit/` — verify before claiming.
- **Fuzzy, case-insensitive completion with descriptions; empty-prompt
  history offers.** adopt in spirit (done, PH03): Tab completion for
  commands/files/vars/users + `.comp` files; add descriptions/fuzzy
  ranking only if dogfooding (PH05) asks.
- **History search showing time + exit status.** consider (PH05):
  our history records timestamps (done, PH03); surfacing status in
  search needs a check of what we store/display today.
- **Mode flags in one binary** (`--posix/--minimal/--secure` per
  CSV). consider (future) the *idea* of restrictive modes beside
  `--private` (done, PH03) and strict modes (done, PH04); unresolved
  whether cjsh modes exist as CSV describes — do not copy flags on
  CSV authority.
- **Agent mode** (sends buffer to a user-configured AI CLI; suggestion
  loads into editor, runs only on Enter). reject in core: no network/AI
  in tam-clam core. The "never auto-run a suggestion" rule matches our
  autosuggest discipline (done, PH03).

## Things to avoid

- **C++/CMake/Ninja build weight and rapid breaking change.** reject
  as a model: C17+libtam, `make` only.
- **Customizable keybindings contradicting mnemonic design.** reject
  any non-mnemonic defaults; our keys are Fred's decision (PH03).

## Where to look

- CSV repo: https://github.com/CadenFinley/cjsh — README
  (completions, diagnostics, agent mode, security note "`--secure` is
  not a sandbox"), docs at cadenfinley.github.io/cjsh, `SECURITY.md`,
  `THIRD_PARTY_NOTICES`.
- Unresolved: `--posix/--minimal` existence; POSIX conformance figures
  (CSV: unverified).
