# busybox ash

*Source basis: read from source 2026-11-17 (commit in UPSTREAM.md); refreshed against CSV survey 2026-12-19.*

## What it is

- **Language:** C; `shell/ash.c` is 15,370 lines in one file.
  **License:** busybox as a whole is GPL v2 only, so we take ideas, never
  code (see `UPSTREAM.md`). `ash.c` keeps the original BSD notice.
- **Scope:** the shell of busybox, derived from dash, used on embedded
  systems, Alpine Linux and initramfs images. `hush.c` (13,063 lines) is
  a second, independent shell in the same tree (see `busybox-hush.md`).
  Principal developer: BusyBox project; Denys Vlasenko maintainer;
  Almquist lineage. Active.

## Ideas worth taking

- **Bash features as build-time options** (`ENABLE_ASH_BASH_COMPAT` and
  152 `BASH_*` switches): a dash base with `[[`, `${var/x/y}`, `$'...'`
  and arrays-lite added one by one. It confirms our plan: a POSIX core,
  then the extras, each separable. — adopt (done, PH02 then PH04; as
  run-time options, not build-time ones).
- **A complete line editor in 3,100 lines** (`libbb/lineedit.c`): history,
  tab completion, UTF-8, vi mode. A size target for ours; the vi mode is
  the part we deliberately do not follow. — adopt (done, size goal
  PH03 0.2.0).
- **Tests as a script plus its expected output** (`shell/ash_test/ash-*/`
  with `.tests` and `.right` files). The same shape as our
  `tests/scripts/` (`.sh` and `.out`). — adopt (done, PH01 0.0.1).
- **Works without an MMU** (`vfork` only). Shows that a shell can avoid
  `fork` almost everywhere; relevant to rescue/initramfs thrift even
  though tam-clam targets normal hardware. — consider (PH06, with
  dash's `vfork` idea).
- **Multicall-binary trimming:** one binary, applets switched at build
  time. The lesson for tam-clam is negative-space: know the cost of
  every feature so PH06 can defend each one. — consider (PH06 audit).

## Things to avoid

- **One 15,000-line file.** Our modules stay under about 800 lines.
- **Features chosen at build time.** Scripts then behave differently on
  two busybox builds. tam-clam always has the same features; strict
  modes are run-time options.
- **Taking code.** GPL v2-only cannot combine with tam-clam's
  GPL-3.0-or-later (`UPSTREAM.md`); ideas only, however BSD-headed
  `ash.c` looks.

## Where to look

- `shell/ash.c`, `shell/hush.c`, `shell/math.c` (arithmetic),
  `libbb/lineedit.c`, `shell/ash_test/`.
- Local clone: `~/Code/busybox` (read 2026-11-17 at the commit in
  `UPSTREAM.md`; CSV URL `https://busybox.net/`).
