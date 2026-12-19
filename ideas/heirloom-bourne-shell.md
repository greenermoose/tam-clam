# Heirloom Bourne Shell

*Source basis: CSV survey 2026-12-19, checked against primary repo/docs 2026-12-19.*

## What it is

- **Language:** C. **License:** unresolved in the CSV ("Caldera/BSD-4-like
  (partial unresolved)") — check the source tree before any use; ideas
  only until resolved.
- **Scope:** Gunnar Ritter's portable variant of the traditional Unix
  shell, derived from OpenSolaris code, implementing the SVR4/SVID3
  level (its project page, read 2026-12-19). Explicitly *not*
  POSIX-conforming where POSIX.2 broke Bourne behaviour; kept stable
  for decades as a no-surprises scripting language and a legacy-script
  runner. Invoked as `jsh` on a terminal it adds job control.
  Historical; 2007 stable. Repo: `http://heirloom.sourceforge.net/sh.html`
  (CVS on SourceForge).

## Ideas worth taking

- **A backward-looking behaviour oracle.** The project page's own uses
  — script portability testing and processing legacy scripts — are
  exactly PH06's needs in reverse: run the corpus under Heirloom to
  learn which scripts depend on pre-POSIX Bourne behaviour, then decide
  consciously whether PH06 supports, warns on, or refuses each. —
  adopt (PH06 corpus triage; no code taken).
- **Stability as a stated product.** "Stable for nearly twenty years,
  and will remain so" is a feature users can build on. Once tam-clam
  is `/bin/sh`, that sentence must be true of us; PH06 is where the
  freeze rules get written. — adopt (PH06 stance).
- **`jsh`: job control as a personality, not a rebuild.** Same shell,
  job control when invoked under that name on a terminal. Cheap
  precedent for tam-clam's explicit modes (see `bosh.md`). — consider
  (PH06 naming only; modes already exist).
- **Deliberate feature refusal** (no history, no completion) framed as
  concentration, not poverty. A reminder that PH05 dogfooding comforts
  must never leak into script semantics. — adopt (done, PH03/PH04
  split kept).

## Things to avoid

- **Pre-POSIX semantics as defaults.** Echo flags, `test` quirks and
  expansion corners where Bourne and POSIX disagree: we follow POSIX
  (done, PH02).
- **Unresolved licence.** Do not take code; the CSV flags it, so do
  we.

## Where to look

- `http://heirloom.sourceforge.net/sh.html`, the `sh(1)` manual and
  `CHANGES` linked there; Sven Mascheck's Bourne shell pages (linked
  from the project page) for the historical differences.
