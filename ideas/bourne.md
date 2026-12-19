# Bourne shell (original V7)

*Source basis: Starter notes from CSV survey 2026-12-19 (secondary sources); check before acting*

## What it is

- **Era/language:** V7 Unix 1979 / early System V. Stephen R.
  Bourne; C via an ALGOL 68 macro preprocessor (per the CSV).
- **Scope:** The first Unix shell that is a programming language:
  exported environment, `${parameter:-default}` forms,
  substitution, here-documents, `trap`/`eval`, and general
  fd redirection (`n>&m`).
- **Status:** Historical original; POSIX `sh` is its descendant.
  **License:** AT&T proprietary / Caldera historic; CDDL in the
  OpenSolaris branch (per the CSV). No standalone repo.

## Ideas worth taking

- **The compatibility baseline itself.** adopt (PH01–PH06, done/
  planned): V7 forms are the floor POSIX froze. Where we deviate
  (strict modes, arrays), it is opt-in so a V7 script still runs.
- **Exported environment and `${default}` parameter forms.**
  adopt (PH01, done): small, composable, and still the daily
  spelling of "use this if unset".
- **Here-documents, `trap`, `eval`, fd redirection.** adopt
  (PH01/PH02, done), with `eval` kept honest: it re-parses, so
  lint mode should flag risky `eval` use (PH02, done).

## Things to avoid

- **The ALGOL 68 macro-preprocessor build.** A language nobody
  can now build is a warning, not a model. reject; plain C17.
- **Treating the baseline as a ceiling.** V7 has no functions
  worth the name, no `local`, no arrays; refusing those because
  1979 lacked them would fail Fred's 2026-11-17 decision.
  reject that reading of "compatibility".

## Where to look

- CSV: no public repo found (partial). Oracle practice: run any
  doubtful script against dash and `bash --posix` (synthesis §4)
  rather than against V7 reconstructions.
