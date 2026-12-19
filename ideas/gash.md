# Gash

*Starter notes from CSV survey 2026-12-19. Check against source before acting.*

## What it is

- **Language:** Guile Scheme. **License:** GPLv3 or later (matches tam-clam).
- **Scope:** a POSIX sh implemented in Guile; also a shell AST library and a
  Guix bootstrap seed. **Platform:** Linux/Guix/Debian.
- **Status:** limited, not recommended as a daily shell (slow).

## Ideas worth taking

- **Grammar as an AST library:** one parser that other tools can consume,
  separate from the executor. adopt (PH06) as the model to keep in mind for
  exposing tam-clam's own parser/AST to `tam-clam --lint` and test harnesses;
  our parser already exists (PH01–PH02, done), so this is about its shape.
- **Bootstrap from a small, readable implementation:** a tiny seed shell that
  can build the real one. consider (future); relevant only if Tamlinux ever
  needs a from-source rescue/boot image (see `sash.md`, `toybox-sh.md`).

## Things to avoid

- **Slow, limited runtime as the product.** reject. Gash itself says not to
  use it as a shell; C17 speed is a tam-clam requirement.
- **Guile dependency.** reject; no Scheme in tam-clam.

## Where to look

- `https://codeberg.org/guix/gash` — README and AST library surface.
