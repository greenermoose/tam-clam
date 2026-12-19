# bosh (Schily Bourne Shell)

*Source basis: CSV survey 2026-12-19, checked against primary repo/docs 2026-12-19.*

## What it is

- **Language:** C. **License:** CDDL-1.0 (CSV).
- **Scope:** Jörg Schilling's Bourne shell from OpenSolaris code,
  maintained by volunteers after 2021 in the schilytools collection.
  One codebase builds three personalities: `obosh` (original Bourne),
  `pbosh` (POSIX), and `bosh` (extended). Multibyte support. Runs on
  Linux/BSD/OpenSolaris. Repo: `https://codeberg.org/schilytools/schilytools`
  (checked 2026-12-19; the CSV notes the primary repo was not opened
  during the survey).

## Ideas worth taking

- **Personalities from one codebase.** obosh/pbosh/bosh are the same
  source with different default option sets — strict Bourne, POSIX,
  and extended. That is the cleanest existing model for tam-clam's
  PH06 problem: one binary that can be `/bin/sh`-strict, POSIX-default,
  or interactive-extended, with the personality visible and testable
  rather than emergent. — adopt (done in spirit: PH02 POSIX core +
  PH04 strict modes; PH06 name the personalities explicitly).
- **A historical Bourne oracle next to a POSIX one.** Running a script
  under obosh then pbosh separates "pre-POSIX Bourne" assumptions from
  "POSIX extension" assumptions. For PH06 corpus triage that pair is
  more informative than either alone. — consider (PH06; with
  `heirloom-bourne-shell.md`, the two historical oracles).
- **Multibyte handled in the base shell, not bolted on.** bosh treats
  multibyte characters as first-class in patterns and editing. Our
  editor is UTF-8-first already (PH03); the pattern/glob side is the
  part to audit. — consider (PH06 audit).

## Things to avoid

- **Personality by binary name alone.** Scripts must be able to ask
  which mode they are in (`set -o` output), not guess from `argv[0]`.
  tam-clam's modes are explicit options; keep them so.
- **CDDL code.** Ideas only; CDDL-1.0 does not mix with tam-clam's
  GPL-3.0-or-later without a licence decision.

## Where to look

- `https://codeberg.org/schilytools/schilytools`, `sh/` subtree
  (obosh/pbosh/bosh build variants and the sh manual).
