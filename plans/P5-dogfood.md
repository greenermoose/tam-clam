# P5: Dogfood (0.4.x)

**Status:** in progress (0.4.4; Fred has been using tam-clam as his interactive shell since Tamlinux 0.7.0).

## Goal

Fred uses tam-clam as his everyday interactive shell, and its bugs and
remaining interactive or POSIX gaps get found and fixed in daily use.

## Versions

- **0.4.0** Delivered in Tamlinux 0.7.0 (built and installed with `make`
  and `make install` from pinned Git sources). Fred uses `tam-clam` as his
  everyday interactive shell with `~/.rc` loaded on startup; Fred's login
  shell stays bash until he says otherwise. Includes Wayland/X11 `Ctrl+V`
  system clipboard paste with internal fallback (`1943fdf`).
- **0.4.1** Complete the remaining POSIX.1-2024 shell options:
  `-v`/`verbose` (`set -v` / `set -o verbose`; standalone `tam-clam -v`
  remains `--version`), `-b`/`notify` (immediate background job
  notifications), `-h`/`hashall` (on by default; `set +h` disables PATH
  lookup caching), and `-o ignoreeof` (interactive EOF guard).
- **0.4.2** Indirect expansion (`${!x}`, the value of `x` names the parameter)
  and prefix name listing (`${!prefix*}` / `${!prefix@}`). Array key listing
  (`${!a[@]}` / `${!a[*]}`) is unchanged. Unsupported `!` forms are refused
  with a clear error, never approximated.
- **0.4.3** `declare -f` and `typeset -f` print stored function bodies as
  reparseable shell source (`name() { ... }`); `declare -F` stays names-only.
  The unparser writes raw word text so quoting and expansions survive and
  refuses any construct it cannot print exactly.
- **0.4.4** Builds on libtam 0.20.6, whose key decoder reports Ctrl with
  `\ ] ^ _` as those characters (Ctrl+\ used to come back as `|`) and
  releases a cut-off escape sequence on the timeout as Alt+[ or Alt+O.
  The line editor's timeout branch now cancels only on a lone Esc.
- **0.4.x** Fixes from daily use recorded in `bugs/` and P6 `/bin/sh`
  readiness checks (startup/memory benchmark vs `dash` and `bash`, system
  `/bin/sh` script audit).

## Decided

- Tamlinux 0.7.0 is the first release carrying `tam-clam` for interactive
  dogfooding; Fred has been using `tam-clam` as his shell since 0.7.0
  (recorded 2026-11-28).
- Interactive startup configuration lives in `~/.rc` (active since 0.3.8).
- Standalone `tam-clam -v` remains `--version`; `set -v` / `set -o verbose`
  and `tam-clam -o verbose` control POSIX verbose mode (2026-11-28).
- `opt_hashall` (`-h`) defaults to on, matching existing PATH caching
  (2026-11-28).

## Acceptance

- A week of daily use with no crash and no lost history.
- Every bug found has a regression test.

## Open points

- Any additional `~/.rc` ergonomics or daily-use fixes surfaced during
  ongoing Tamlinux 0.7.x dogfooding.
