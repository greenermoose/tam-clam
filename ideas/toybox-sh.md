# Toybox sh (toysh)

*Starter notes from CSV survey 2026-12-19. Check against source before acting.*

## What it is

- **Language:** C. **License:** BSD/0BSD (partial — exact per-file terms unresolved).
- **Scope:** one multicall binary (shell + coreutils); `mkroot` builds a
  boot-to-shell test image. **Platform:** Linux/Android/embedded.
- **Status:** active; its shell is incomplete/pending (CSV) — not a POSIX reference.

## Ideas worth taking

- **`mkroot` boot-to-shell image as a test rig:** boot a minimal system whose
  whole job is to land you in a shell, to prove boot + shell independently.
  consider (PH06) for tam-clam `/bin/sh` testing on a clean rootfs.
- **One static-ish binary for rescue/demo:** permissive licence makes it a
  candidate rescue shell where tam-clam is not yet installed. consider
  (PH06); never a replacement for tam-clam on a full Tamlinux (see `sash.md`).

## Things to avoid

- **Treating an incomplete shell as `/bin/sh`.** reject (PH06); tam-clam
  targets POSIX.1-2024 on full Linux, not a multicall demo.
- **Multicall-binary complexity in tam-clam.** reject; one program, one job.

## Where to look

- `https://codeberg.org/landley/toybox` — `toysh`, `mkroot` scripts.
