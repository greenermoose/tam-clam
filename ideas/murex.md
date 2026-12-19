# Murex

*Source basis: CSV survey 2026-12-19, checked against primary repo
README 2026-12-19. Starter notes — not read from source; check
before acting.*

## What it is

- **Language:** Go. **License:** GPL-2.0 per CSV (exact suffix/version
  unverified — CSV verification "Partial"; check the file header
  before any code use, and note GPL-2.0-only code cannot combine with
  GPL-3.0-or-later).
- **Scope:** stable per README; Linux/macOS/FreeBSD. A shell/scripting
  environment with typed, content-aware pipelines (JSON/YAML/XML/CSV),
  inline spell-check, context hint text, man-page completion harvesting,
  try/catch and in-language test/debug tooling.

## Ideas worth taking

- **Hint text before Enter** explaining a command's behaviour. consider
  (PH05): our highlighting (done, PH03) shows validity; a one-line hint
  under the prompt is new and must stay bounded with no threads/polling.
- **Inline spell-checking of command names.** consider (PH05): cheap
  against PATH/builtin tables; not built. Mnemonic keys only for any
  edit it offers.
- **Man-page completion harvesting** for commands with no completion
  defined. adopt in spirit (done, PH04 `tools/tam-clam-gen-comp`);
  Murex validates doing it at runtime, we generate at build time.
- **Typed pipeline tags** (format travels with the stream). reject
  for the core (synthesis §10): POSIX byte-stream core; consider only
  a stable line format for our own builtins (future), never JSON as
  the pipe type.
- **try/catch and line-numbered errors.** adopt the error goal (done,
  PH02/PH04 strict modes); reject try/catch syntax in the POSIX language.

## Things to avoid

- **Go runtime, GPL-2.0-only code risk, non-POSIX language.** reject
  all three for tam-clam.
- **Script testing frameworks baked into the language.** reject:
  our spec/PTY tests live in the repo (done, PH02/PH03), not in the
  shell language.

## Where to look

- CSV repo: https://github.com/lmorg/murex — README (smart data, hint
  text, spell-check, try/catch), `docs/user-guide/interactive-shell.md`,
  `docs/tour.md`, `gen/` (generated docs/completions).
- Unresolved: exact GPL suffix; whether runtime man parsing is bounded
  enough to mimic.
