# Elvish

*Source basis: CSV survey 2026-12-19, checked against primary repo
README 2026-12-19. Upgraded starter notes — not read from source;
check before acting.*

## What it is

- **Language:** Go. **License:** BSD-2-Clause as CSV records,
  with exceptions confirmed in the README: BSD-3-Clause for
  `pkg/diff`/`pkg/rpc`, EPL-1.0 for `pkg/persistent`, CC-BY-SA-4.0 for
  `pkg/md/spec` — check per-file headers before any code use.
- **Scope:** pre-1.0 but stable for scripting/interactive use;
  Linux/BSD/macOS/Windows. A real language (lists/maps/lambdas/namespaces,
  closures) with a statically linked binary and a programmable editor
  (`pkg/edit/`). CSV also files it under Structured; synthesis §10
  already rejects structured pipes for the core.

## Ideas worth taking

- **Navigation modes in the editor** (`pkg/edit/`): directory-history
  jump ("location mode", zoxide-like), file navigator, history as
  searchable list. consider (PH05): a directory jump list is cheap; not
  built in `src/edit/`. Must use our own mnemonic keys, no vi/readline
  modes.
- **Non-zero exit as exception** unless handled: failed commands throw
  by default. adopt the goal (done, PH04) as our opt-in `strict_errexit`,
  not Elvish's language change.
- **Namespaces/scoping discipline** for variables and modules. consider
  (future): our `local`/`declare` (done, PH04) covers functions; module
  namespaces stay out of the POSIX core.
- **Static single binary.** adopt in spirit (done): C17 + libtam only,
  no Go runtime to ship.
- **Value pipelines beside byte pipelines.** reject for the core
  (see `nushell.md`); a value channel would need conversion at every
  external command.

## Things to avoid

- **Go runtime and non-POSIX language.** reject: C17+libtam only;
  POSIX.1-2024 core.
- **Pre-1.0 breaking changes.** reject as a model: language stability
  matters more than feature pace.
- **Exceptions replacing exit statuses.** reject: keep `$?`/`PIPESTATUS`
  (done, PH02/PH04) and opt-in strict modes.

## Where to look

- CSV repo: https://github.com/elves/elvish — README (licence
  exceptions), `pkg/edit/` (editor modes), docs at elv.sh.
- No local clone read for this note.
