# DIGITAL Command Language (DCL)

*Source basis: Starter notes from CSV survey 2026-12-19 (secondary sources); check before acting*

## What it is

- **Era/language:** VAX/VMS onward; still developed in OpenVMS
  (not dead, per the CSV). Implementation language not verified
  (partial). Digital Equipment Corporation.
- **Scope:** Verb/qualifier grammar — `DIRECTORY/OUTPUT=file` —
  with abbreviation, lexical functions, typed symbols and the
  `CLI$` parser library. Influenced PowerShell (see
  `powershell.md`).
- **Status:** Active in its niche. **License:** proprietary.

## Ideas worth taking

- **One parser library for every command's options.** consider
  (PH05): `tam_parse` in libtam is our version of `CLI$` — every
  builtin declares its options once and gets strict parsing and
  errors for free (0.4.7, done for builtins).
- **Abbreviation with a canonical spelling.** consider (PH03,
  done in editor form): abbreviations and completion may accept
  short forms; the expanded, canonical form is what history and
  scripts keep. Never abbreviation in the script grammar itself.
- **Lexical functions** (`F$IDENTIFICATION` and kin). reject as
  a form: POSIX parameter expansion, `$(...)` and external
  commands cover the ground with bytes-in-pipes composability.

## Things to avoid

- **Verb/qualifier as the core grammar.** It is coherent, but it
  is a second universe from every Unix tool the shell must run;
  synthesis §10 (POSIX core, bytes in pipes) already rejects it.
- **Typed symbols and structured values in pipes.** reject:
  external commands speak bytes; typing lives inside `[[ ]]`,
  arrays and strict modes, not on the wire.

## Where to look

- CSV: no public repo found; secondary sources only (partial).
  The parser-library lesson is already ours via libtam.
