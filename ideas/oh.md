# oh

*Source basis: CSV survey 2026-12-19, checked against primary repo
README 2026-12-19. Starter notes — not read from source; check
before acting.*

## What it is

- **Language:** Go (much of the shell itself written in
  oh). **License:** MIT per CSV (verification "Partial: full name
  not verified" refers to the developer name; confirm LICENSE before
  code use).
- **Scope:** Linux/BSD/macOS (also illumos/Solaris binaries listed),
  ongoing experiment and author's login shell. A reimagined Unix shell:
  simplified quoting/evaluation, rich return values, first-class
  channels/pipes/environments/functions, a list type with **no word
  splitting**, lexical scope, exceptions, modularity, and kernel-style
  **fexprs** (user-defined syntax constructs).

## Ideas worth taking

- **No word splitting as the safe default.** adopt the goal (done,
  PH04) as opt-in `simple_word_eval`/strict modes: POSIX splitting
  stays for compatibility, strict scripts never split/glob unquoted `$x`.
- **Simplified, regular quoting rules.** consider (future) as a
  lint/best-practice rule only (done mechanism, PH02 `--lint`): POSIX
  quoting cannot change under existing scripts.
- **Fexpr extensibility** (define new language constructs). reject
  in core: extensible syntax breaks parse-once predictability and
  `/bin/sh` fitness (PH06). Lua (future, cf. `hilbish.md`) is the
  sanctioned extension path if any.
- **First-class environments/channels.** reject: environments are
  byte strings in `environ` (done, PH01); channel objects are structured
  pipes by another name (synthesis §10).
- **Rich return values/exceptions.** reject language change; keep
  `$?` + `PIPESTATUS` (done) and strict modes (done, PH04).

## Things to avoid

- **Go runtime, self-hosted bootstrap complexity, non-POSIX language.**
  reject: C17+libtam single-language build; POSIX.1-2024 core.
- **Table-stakes redesign ("flaws are historical").** reject premise
  for tam-clam: Fred chose POSIX exactly, with opt-in fixes.

## Where to look

- CSV repo: https://github.com/michaelmacinnis/oh — README (design
  list, `.oh-rc`), release binaries per-OS.
- Unresolved: fexpr supervision/safety model; how scripts port (none
  — new language).
