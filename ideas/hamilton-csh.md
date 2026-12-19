# Hamilton C shell

*Source basis: Starter notes from CSV survey 2026-12-19 (secondary sources); check before acting*

## What it is

- **Era/language:** OS/2, then Windows; OS/2 line discontinued
  2003, Windows line a supported niche (per the CSV). C.
  Nicole Hamilton.
- **Scope:** A clean-room C shell: csh-family syntax compiled
  rather than interpreted, procedures with locals and floating
  point, threads instead of forks, and native Windows
  conventions throughout.
- **Status:** Niche-active on Windows. **License:** commercial
  proprietary.

## Ideas worth taking

- **Procedures with locals as a matter of course.** adopt in
  POSIX-compatible form (PH04, done): `local` exists here
  because shells without it leaked globals into every script;
  Hamilton shows the need is universal, not bash-specific.
- **Compile the script, don't re-read it.** consider (PH06):
  parse-once (synthesis §1) already gives us a tree per command;
  compiling ahead is only worth it if `/bin/sh` profiling asks.

## Things to avoid

- **Threads instead of fork.** reject: synthesis §9 — no
  threads/timers/polling in the core; fork/exec of byte-speaking
  externals is the POSIX process model we must fit (PH06).
  A threaded shell cannot be a transparent `/bin/sh`.
- **C-shell syntax, however clean-room.** reject: the language
  verdict in `csh.md` and synthesis §10 stands; a tidier csh is
  still not POSIX and still cannot run the world's `sh` scripts.
- **Floating point and Windows conventions in the core.**
  reject: not POSIX, not needed by external byte tools.

## Where to look

- CSV: no public repo found; author's preface (per the CSV).
