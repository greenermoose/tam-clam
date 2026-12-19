# bashlex

*Starter notes from CSV survey 2026-12-19. Check against source before acting.*

## What it is

- **Language:** Python. **License:** GPL-3.0-or-later (matches tam-clam, but see runtime ban below).
- **Scope:** a Bash parser producing a reentrant AST; executes nothing;
  `split()` breaks a command line into words. **Platform:** cross-platform Python.
- **Status:** mature/slow 0.18 (CSV).

## Ideas worth taking

- **Parse-only AST with a `split()` helper:** static tools get a trustworthy
  word/command breakdown without running anything. adopt (PH06) as a
  requirements reference for `tam-clam --lint` and any `tam-last` script
  inspection — our own parser already does this (PH01–PH02, done); the lesson
  is API shape, not code.
- **Documented parser limits as a feature list:** CSV notes arithmetic and
  complex `${...}` limitations. consider (PH06): publish tam-clam parser
  limits/edge cases the same way, in the lint docs.

## Things to avoid

- **Python implementation in Tamlinux repos.** reject; no Python — not in
  tam-clam, its tests, or its helpers (Plan 68).
- **Slow transliterated parser as a production analyser.** reject (PH06);
  a C parser from our own grammar is both faster and exact.

## Where to look

- `https://github.com/idank/bashlex` — parser and AST nodes.
