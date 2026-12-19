# Almquist shell (ash original 1989)

*Source basis: Starter notes from CSV survey 2026-12-19 (secondary sources); check before acting*

## What it is

- **Era/language:** BSD/System V, 1989. Kenneth Almquist. C.
- **Scope:** A small, fast, free System V shell — small enough
  to live embedded — deliberately without line editing or
  history, on the argument that the terminal driver and job
  control were the terminal's business.
- **Status:** Historical original; dash and BusyBox ash descend
  from it (see `dash.md`, `busybox-ash.md`). **License:** custom
  ASH licence originally; BSD descendants differ — flagged as a
  trap in the CSV, so take ideas, never code, without checking.

## Ideas worth taking

- **Small and fast as correctness.** adopt (PH01, done): the
  per-command arena, byte-at-a-time stdin and refusal discipline
  are ash's virtues restated; dash remains our PH06 yardstick.
- **Separate the editor from the language.** adopt the boundary
  (PH03, done), invert the conclusion: Almquist omitted editing;
  tam-clam keeps the POSIX core editor-free in scripts and adds
  the editor only interactively, in libtam.
- **A free BSD-lineage POSIX shell exists.** adopt as confidence
  (PH06): dash proved the `/bin/sh` target is reachable in a few
  thousand lines of C; the licence trap is why we write our own.

## Things to avoid

- **No editing, no history, full stop.** reject for interactive
  use: PH03/PH05 exist because Fred types in this shell daily;
  ash's omission was a 1989 embedding trade-off, not a virtue.
- **Any original ASH code.** reject until licence is verified
  line by line; the CSV flags it, and UPSTREAM discipline applies.

## Where to look

- CSV: original comp.sources.unix posting archive (see the URL
  in the CSV). Living descendants: `dash.md`, `busybox-ash.md`.
