# sash (stand-alone shell)

*Starter notes from CSV survey 2026-12-19. Check against source before acting.*

## What it is

- **Language:** C. **License:** permissive notice (partial in CSV — verify before any reuse; CSV URL is the Debian packaging repo, not upstream).
- **Scope:** a stand-alone static rescue shell, usable as `init=/bin/sash`,
  with `-cp`/`-tar`/`-mount`-style builtins so rescue needs no external tools.
- **Platform/status:** Linux/Unix rescue; upstream v3.8 (2014), Debian packaged.

## Ideas worth taking

- **Rescue builtins for the tools you need when the system is broken:**
  copying, untarring, and mounting from inside the shell itself. consider
  (PH06) for a tam-clam rescue mode only if Tamlinux's initramfs ever needs
  it; tam-clam targets `/bin/sh` on a healthy full Linux first.
- **Static, dependency-free emergency shell:** the model for "works when
  libc/rootfs are broken." consider (PH06) as a requirement checklist.

## Things to avoid

- **sash as the daily or `/bin/sh` shell.** reject (PH06); it is a rescue
  tool, not POSIX-complete, and stale upstream (2014).
- **Unverified licence/packaging provenance.** unresolved — check upstream
  terms before copying any code; ideas only until then.

## Where to look

- `https://salsa.debian.org/md/sash.git` (CSV; packaging) — verify upstream terms separately.
