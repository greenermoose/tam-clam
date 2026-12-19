# FreeBSD sh

*Source basis: Starter notes from the CSV survey 2026-12-19. Check against source before acting.*

## What it is

- **Language:** C. **License:** BSD-3-Clause (CSV).
- **Scope:** the base system's `sh` in the FreeBSD source tree —
  conservative Almquist-ash lineage, libedit-based line editing,
  tuned over decades for system scripts. There is no standalone repo;
  it lives at `bin/sh` in `src`. Active base shell; also used by
  Chimera Linux. Principal developer: FreeBSD project.
  CSV URL: `https://cgit.freebsd.org/src/atom/bin/sh?h=stable/12`.

## Ideas worth taking

- **Conservative evolution as policy.** FreeBSD sh changes slowly,
  adds little, and breaks nothing system scripts depend on. That is
  the PH06 temperament tam-clam needs once it is `/bin/sh`: decades of
  scripts outrank any new idea, including our own. — adopt (done,
  PH06 stance in `ROADMAP.md`).
- **Concrete startup policy rules** (CSV: profile-dir rules): which
  files are read for login vs interactive vs script shells, in what
  order, is specified behaviour, not folklore. tam-clam already loads
  `~/.rc` for interactive runs (PH04 0.3.8); writing the full table
  down before PH06 prevents startup surprises. — adopt (done, PH04;
  PH06 document the table).
- **No-shebang handling** (CSV): when a script without `#!` is executed,
  fall back to running it with `sh` rather than failing. System scripts
  and old installers depend on this; it is observable `/bin/sh`
  behaviour, not an extension. — adopt (done, PH01 exec fallback;
  verify in PH06 spec suite).
- **libedit for editing, shell for language.** FreeBSD sh keeps the
  editor a library dependency and the language clean. tam-clam's
  libtam editor is the same separation with our own keys. — adopt
  (done, PH03 0.2.0).

## Things to avoid

- **libedit/vi assumptions leaking into language choices.** Editing
  defaults must never change what a script means (PH06).
- **Assuming a standalone repo exists.** Fixes land in the base tree;
  citing "FreeBSD sh behaviour" needs a tree revision, not a version
  number.

## Where to look

- `bin/sh` in the FreeBSD `src` tree (CSV URL above); `sh.1` for the
  startup-file rules. No local clone was read for this note.
