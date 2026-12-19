# mrsh / libmrsh

*Verified against the primary README (git.sr.ht/~emersion/mrsh, fetched 2026-12-19): "POSIX compliant, no less, no more", "Simple, readable code without magic", "Library to build more elaborate shells", MIT. Activity looks quieter than CSV's "work in progress" suggests — recheck before relying on it.*

## What it is

- **Language:** C99. **License:** MIT (README).
- **Scope:** a minimal POSIX shell *and* a library (libmrsh) intended as the
  core for more elaborate shells. **Platform:** POSIX/Linux/BSD.
- **Status:** work in progress (CSV); upstream log fetched shows commits ~4 years old.

## Ideas worth taking

- **Library parser/AST separate from the shell binary:** highlighters,
  linters, and other shells can reuse the parser without executing anything.
  adopt (PH06) as a design reference — this is the key theme for
  `tam-clam --lint` and for `tam-pane`/`tam-last` highlighting: expose our
  parser/AST cleanly, keep execution thin on top.
- **"No less, no more" POSIX scope with readable, magic-free C.** adopt
  (PH06) as a discipline check for our `/bin/sh` core; extras stay opt-in
  (already our PH04 pattern, done).
- **Thin shell over a library** (Meson or POSIX make in README): consider
  (PH06) when judging how tam-clam should split `libtam`-adjacent code.

## Things to avoid

- **Adopting a quiet/upstream-stale shell as a dependency.** reject; read
  the code, write our own (UPSTREAM.md), and verify activity/completeness first.
- **A second POSIX implementation inside tam-clam.** reject; one parser.

## Where to look

- `https://git.sr.ht/~emersion/mrsh` — README, `main.c`/library API, parser sources at the fetched tree.
