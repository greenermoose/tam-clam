# pdksh

*Source basis: Starter notes from the CSV survey 2026-12-19. Check against source before acting.*

## What it is

- **Language:** C. **License:** public domain with ISC-like parts (CSV).
- **Scope:** the Public Domain Korn Shell — a free ksh88 clone written
  when AT&T ksh was proprietary, by Eric Gisin; later maintained by
  MacMillan/Gerraty/Rendell. Gave Unix a free ksh with editing, job
  control, arrays and `select` decades before ksh93 was free.
  Historical; its descendants (mksh, oksh, loksh, OpenBSD ksh) are the
  living line. No public repo found (CSV). Unix/BSD/OS/2 era.

## Ideas worth taking

- **The ancestor argument.** pdksh proves a ksh-dialect shell can be
  small, portable C with no proprietary runtime — the lineage mksh,
  oksh and loksh all continue. For tam-clam it is evidence that
  PH04's extras-in-a-small-shell bet was right. — adopt (done, PH04;
  historical note only).
- **`select` menu builtin** (inherited from ksh88): numbered menus over
  a list, typed with `case`. Interactive convenience in scripts; POSIX
  never took it and bash's `select` answers the same need. — consider
  (future; only on Fred's dogfooding evidence).
- **Editing and job control in a plain C shell**, before either was
  standard: the reminder that interactive quality is not a modern
  invention to bolt on, but a decades-old expectation PH03 had to meet.
  — adopt (done, PH03 0.2.0–0.2.2).
- **Public-domain licensing as distribution strategy.** The reason
  descendants could fork freely for thirty years. tam-clam is
  GPL-3.0-or-later by choice; pdksh shows the other end of the scale
  and why the choice matters for who may embed the shell. — consider
  (no action; recorded for Fred).

## Things to avoid

- **ksh88 quirks fossilised as defaults** where POSIX.1-2024 or bash
  differ; descendants already diverged from pdksh here, correctly.
- **Treating "no public repo found" as "source unavailable."** The
  descendants' trees carry the lineage visibly; cite those instead.

## Where to look

- No repo (CSV). Read the lineage in its descendants: `mksh.md`,
  `oksh.md`, `loksh.md` idea files, and their sources.
