# oksh

*Source basis: CSV survey 2026-12-19, checked against primary repo/docs 2026-12-19.*

## What it is

- **Language:** C99. **License:** public domain with BSD/ISC parts
  (CSV). Principal developer: ibara / OpenBSD contributors. Active.
- **Scope:** a portable OpenBSD `ksh` (based on pdksh), entirely
  self-contained, aiming at maximal portability across operating
  systems and C compilers. Its README lists over twenty supported
  operating systems (OpenBSD through Haiku, QNX, SerenityOS) and
  compilers from gcc/clang down to tcc and CompCert, with only ncurses
  optional (for screen clearing; `--disable-curses` turns it off).
  Repo: `https://github.com/ibara/oksh`.

## Ideas worth taking

- **Maximal portability as a discipline, not a feature.** Self-contained
  source, C99-only assumptions, a `configure` that emits a POSIX
  Makefile, out-of-tree (`VPATH`) builds, and plain cross-compile by
  setting `CC`/`CFLAGS` and passing `--no-thanks` to skip probes.
  Tamlinux targets one distro, but the habit — no probing, no generated
  config headers, POSIX interfaces only — is exactly what keeps a
  `/bin/sh` build boring and auditable. — adopt (done, PH01 build
  shape: plain Make, no configure probing).
- **Upstream-first changes.** oksh's stated aim is to carry changes
  back to OpenBSD ksh rather than fork behaviour. For tam-clam the
  analogue is our spec-suite habit: when POSIX or bash disagrees with
  us, the standard wins and the test records it. — adopt (done, PH02).
- **Minimal optional dependencies.** ncurses is used only if found and
  can be disabled; the shell never needs it. tam-clam's equivalent is
  libtam-only: the editor must not quietly acquire a terminfo
  dependency. — adopt (done, PH03).
- **Portability-tested POSIX surface.** ksh88-derived shells that run
  everywhere tend to avoid the corners that only work on one libc —
  precisely the corners PH06 system scripts will hit. — consider
  (PH06: smoke-test script corpus portability, no porting work itself).

## Things to avoid

- **Porting effort itself.** Supporting exotic compilers and operating
  systems is oksh's purpose; Tamlinux's is one Arch rootstock. The
  discipline transfers, the matrix does not.
- **ksh dialect quirks** inherited from pdksh/OpenBSD ksh where bash
  differs (see `mksh.md`).

## Where to look

- `https://github.com/ibara/oksh`, README (supported systems/compilers,
  configure options).
