# Amber

*Source basis: CSV survey 2026-12-19, checked against primary repo
README 2026-12-19. Starter notes — not read from source; check
before acting. **BOUNDARY: not a shell** (CSV).*

## What it is

- **Language:** Rust compiler. **License:** LGPL-3.0 per CSV, marked
  "(partial, older GPL-3.0)" — **unresolved**: confirm current LICENSE
  before any code use.
- **Scope:** compiler on Linux/macOS/WSL; output is Bash/Ksh/Zsh
  scripts. **Not a shell:** a typed, high-level language that compiles
  to shell scripts with forced failure handling and no runtime —
  the artifact is plain shell, meant to be auditable (CSV principal:
  Pawel Phoenix Karas; README: "not ready for extended usage", alpha).

## Ideas worth taking

- **Typed authoring, plain-shell artifact.** consider (future, outside
  tam-clam): for Tamlinux installer/boot-risk scripts, a typed source
  that compiles to readable POSIX sh we can audit and `--lint` (done,
  PH02) is attractive — but the compiler/runtime questions sit with
  Grow/`make` tooling, not the shell.
- **Forced failure handling at authoring time** (unhandled failures
  are compile errors). adopt the pressure (done, PH04): strict modes +
  lint push the same discipline inside POSIX itself.
- **No-runtime output.** adopt (done, PH01 onward): tam-clam scripts
  are plain text; nothing to embed or version-skew.

## Things to avoid

- **Depending on Amber (alpha, licence unresolved) for Tamlinux
  scripts.** reject for now: unreviewed compiler in the critical install
  path is worse than careful POSIX + strict modes.
- **Bash/Ksh/Zsh output assumptions.** reject as a tam-clam requirement:
  our target is POSIX.1-2024 output/interchange (PH06).

## Where to look

- CSV repo: https://github.com/amber-lang/amber — README (alpha
  warning), docs at docs.amber-lang.com, emitted-script examples.
- Unresolved: current licence; POSIX-sh output support; failure-handling
  rules in detail.
