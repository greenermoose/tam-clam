# tcsh

*Source basis: CSV survey 2026-12-19, checked against primary repo/docs 2026-12-19.*

## What it is

- **Language:** C. **License:** BSD-3-Clause per the CSV (marked
  partial; check the tree's `COPYING` files before any use).
- **Scope:** the C shell with a line editor; TENEX lineage (`csh`
  compatible plus completion and line editing). Still shipped widely;
  was the default root shell on FreeBSD until 14.0. Maintained by the
  tcsh project. Repo: `https://github.com/tcsh-org/tcsh` (read-only
  mirror; bugs go to `bugs.astron.com`).

## Ideas worth taking

- **History substitution** (`!!`, `!$`, `!-2`), which bash took from csh.
  Interactive-only: in scripts it makes a file's meaning depend on the
  reader's history, which breaks PH06 reproducibility. Not built in
  `src/` yet. — consider (PH05, interactive mode only, off in scripts).
- **`autolist` and command spelling correction.** Listing completions
  without a second Tab, and correcting mistyped commands. Early versions
  of what zsh and fish do better (see `zsh.md`, `fish.md`); our editor
  already lists completions and highlights unknown commands. —
  consider (PH05, correction prompt only).
- **Completion as a first-class interactive feature** (filename and
  command completion with `glob`/`complete` variables). tcsh proved in
  the 1980s that interactive shells live or die by completion quality,
  decades before zsh industrialised it. — adopt (done, PH03 0.2.3,
  better shaped).

## Things to avoid

- **The csh language.** Its grammar is irregular and its error handling
  weak; Tom Christiansen's "Csh Programming Considered Harmful" lists
  why. reject (PH06: a second dialect to support is a cost with no
  script base to serve).
- **`set`/`unset` variable syntax and `foreach`/`switch` spellings**
  that collide with POSIX meanings while meaning something else.
- **History substitution in script files** for the reason above.

## Where to look

- `https://github.com/tcsh-org/tcsh`, `BUILDING`; the tcsh manual's
  completion and editor sections.
