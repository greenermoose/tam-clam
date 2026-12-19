# yash

*Source basis: CSV survey 2026-12-19, checked against primary repo/docs 2026-12-19.*

## What it is

- **Language:** C99 (ISO/IEC 9899:1999). **License:** GPL v2 per its
  README; the CSV records `GPL-2.0 (partial or-later)`. Treat as
  GPL v2-only until the `COPYING` file is checked: ideas only either
  way, since tam-clam is GPL-3.0-or-later (`UPSTREAM.md`).
- **Scope:** "yet another shell", written by Magicant to be the most
  POSIX-compliant shell in the world while supporting daily interactive
  use. The README states full POSIX.1-2024 support except documented
  nonconformances. Stable maintenance. Repo:
  `https://github.com/magicant/yash`.

## Ideas worth taking

- **A reference for POSIX's corner cases.** yash's `posixly-correct`
  mode, its manual's POSIX notes, and its documented nonconformances
  explain what POSIX requires, case by case. For PH06 this is the
  strictest available oracle besides the standard itself. — adopt
  (done, PH02 spec suite as reference; PH06 add yash where installed).
- **Strict POSIX plus rich interactivity in one small C99 shell.**
  yash is the existence proof that PH06's goal (fit `/bin/sh`) and good
  interactive use are not a trade-off. — adopt (done, architecture
  PH01–PH04).
- **Command-line prediction** from history, like fish's suggestions.
  — adopt (done, PH03 0.2.4 dimmed history suggestions; see `fish.md`).
- **A careful manual** that marks each feature as POSIX or extension,
  and lists nonconformances explicitly. tam-clam's help should do the
  same before PH06, so a `/bin/sh` substitution is auditable. — adopt
  (done, PH02 docs habit; PH06 nonconformance list owed).
- **Global aliases** (aliases that expand in any position, not only
  command position). Solves the "alias only works first" POSIX wart
  interactively; but global expansion in scripts breaks readability and
  lint. — consider (PH05, interactive only).
- **Arrays, brace expansion, extended globbing** alongside strict
  POSIX. Confirms the PH04 extras list from an independent design. —
  adopt (done, PH04 0.3.0–0.3.2).
- **Socket, pipeline and process redirection.** Powerful (pipeline
  variables without coprocess bookkeeping), but it adds fd plumbing
  beyond POSIX and fights the "bytes in pipes" core. — reject for the
  core; consider (future) only as an opt-in.
- **Fractional numbers in arithmetic expansion.** Same trap as ksh93
  floats: rounding surprises in scripts. — reject (POSIX integers only).
- **Prompt command and command-not-found handler hooks.** The
  not-found hook is the friendly face of our 126/127 messages. —
  adopt (done, hooks PH03 0.2.5; handler PH05).

## Things to avoid

- **Assuming signal numbers and permission bit values** (yash README
  implementation notes). Portable C17 must take them from headers.
- **Predefined completion scripts for 100+ commands shipped in the
  shell.** Ours generates completions from man pages (PH04 0.3.4)
  instead of hand-maintaining a corpus.
- **Null-character truncation assumptions** documented in its README:
  bytes are our business; input handling must define NUL behaviour
  explicitly (lint/PH06).

## Where to look

- `https://github.com/magicant/yash`; README feature list; `INSTALL`;
  `NEWS`; manual at `https://magicant.github.io/yash/doc/` (POSIX
  nonconformance section). The newer Rust rewrite, yash-rs, is also
  worth reading — as an idea source only, since tam-clam bans Rust.
