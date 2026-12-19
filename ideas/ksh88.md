# KornShell original ksh88

*Source basis: Starter notes from CSV survey 2026-12-19 (secondary sources); check before acting*

## What it is

- **Era/language:** AT&T Unix, 1983 (SVR4 era). David G. Korn,
  with Veach/Sullivan on editing (per the CSV). C lineage
  (partial).
- **Scope:** A Bourne superset that also absorbed csh's
  interactive side: first Emacs/vi inline editing in a Unix
  shell, and the basis of POSIX.2 shell work. ksh93 continues
  the line (see `ksh93.md`); this file is the 1983 original.
- **Status:** Historical. **License:** proprietary then; EPL
  from ksh93q onward (per the CSV).

## Ideas worth taking

- **One shell for scripts and for typing.** adopt (decided
  2026-11-17, PH01–PH04 done): no `sh` for files and a different
  shell at the prompt; the editor serves the POSIX language.
- **Inline editing as part of the shell, at the cursor.** adopt
  (PH03, done) the existence, reject (Fred's decision) the keys:
  our mnemonic bindings, no vi mode, readline not the model.
- **POSIX as a floor built by a superset.** adopt (PH02/PH06):
  prove the standard core first, then add widely used extras
  behind opt-in strict modes so POSIX scripts never notice.

## Things to avoid

- **Superset creep without a spec.** ksh88's extras were settled
  by one author's taste; every extra here needs a plan line and
  a test against dash/`bash --posix` first (synthesis §4).
- **Emacs/vi key wars baked into the binary.** reject: named,
  rebindable editor actions (PH03) serve both camps' habits
  without forking the shell's identity.

## Where to look

- CSV: github.com/att/ast (as cited, without scheme; partial).
  Living comparison: `ksh93.md`, `mksh.md`.
