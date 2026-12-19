# schemesh

*Source basis: CSV survey 2026-12-19, checked against primary repo
README 2026-12-19. Starter notes — not read from source; check
before acting. Lua relevance: schemesh is the Scheme analogue of a
Lua/sh hybrid — study its switching discipline, not Scheme.*

## What it is

- **Language:** C + Chez Scheme. **License:** GPL-2.0 per CSV (exact
  suffix unverified — "Partial: handle only"; if GPL-2.0-only, code
  cannot combine with GPL-3.0-or-later: ideas only until checked).
- **Scope:** Linux/FreeBSD/Android, active (1.0.3 packaged per
  CSV). Interactive shell with familiar syntax (pipelines, redirections,
  `{ }` groups, `[ ]` subshells, `$[ ]` substitution) fused with a
  full Chez Scheme REPL: `(` switches to Scheme, `{` back to shell,
  `#!scheme`/`#!shell` directives scope the switch. Since 1.0: structured
  pipelines; also usable as a Scheme library for process management.

## Ideas worth taking

- **Two-syntax switching done explicitly** (`(`/`{`/`#!scheme`,
  scoped to the enclosing form) instead of try-parse fallback. consider
  (future): this is the right shape for any sh/Lua hybrid — an explicit,
  scoped mode marker, never Hilbish-style guess-the-language. Lua 5.5
  (Tamlinux) replaces Chez Scheme; no hybrid is built today.
- **Shell as a library** (load from plain Chez Scheme:
  process/redirection/job API). consider (PH06): same lesson as
  `brush.md`/`dune.md` — a clean process API behind the shell; our
  C modules are the current form.
- **Structured pipelines with shell semantics** (1.0). reject for
  core (synthesis §10) even in this milder form: byte-stream POSIX
  core stays; Scheme-side values living in Scheme is fine because they
  never enter POSIX pipes.
- **Balanced-form multiline editing** (continue line when forms
  unbalanced, cursor over lines). adopt in spirit (done, PH03 line editor)
  for POSIX completeness (quotes/compound commands); bracket-counting
  for Lisp forms is not applicable.

## Things to avoid

- **Chez Scheme runtime, GPL licence risk, second language in core
  scripts.** reject: Lua 5.5 is Tamlinux's scripting language; POSIX
  scripts must run identically with no Lisp/Lua present (PH06).
- **Shell builtins transparently moving to subprocesses** (1.0.1
  background builtins). reject surprise semantics: job control (done,
  PH03) must stay predictable.

## Where to look

- CSV repo: https://github.com/cosmos72/schemesh — README (switching
  rules, structured pipelines, library use), `doc/schemesh_as_library.md`.
- Unresolved: exact GPL suffix; structured-pipeline type rules.
