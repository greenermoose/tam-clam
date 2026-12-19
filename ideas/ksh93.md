# ksh93 (93u+m)

*Source basis: CSV survey 2026-12-19, checked against primary repo/docs 2026-12-19.*

## What it is

- **Language:** C (mostly C89/C90 with some C99 features, per its
  README policy). **License:** EPL-2.0 (CSV `EPL-2.0`).
- **Scope:** David Korn's KornShell, the origin of much of what bash and
  zsh later took: `[[ ]]`, `$(...)`, arrays, `typeset`, coprocesses.
  ksh93u+m is the maintained reboot line, forked from the last stable
  93u+ (2012-08-01) plus backported ksh2020 fixes. Principal developer:
  David Korn (original); 93u+m community. Active reboot. Repo:
  `https://github.com/ksh93/ksh`.

## Ideas worth taking

- **POSIX as a quarantine mode.** ksh93u+m policy (README): changes
  required by the POSIX shell standard are implemented for `posix` mode
  only, to avoid breaking legacy scripts. Exactly our PH06 stance in
  reverse: strict/POSIX behaviour must be a named mode whose breakage is
  deliberate and testable, never a silent default change. — adopt
  (done, PH02 `--posix` spec tests; PH06 to keep the boundary).
- **`${ command; }` no-fork substitution** started here. Saves a fork
  per substitution; same syntax now in bash 5.3 and zsh. — consider
  (PH06).
- **`getopts` with long options and a self-documenting usage string.**
  One string describes the options and produces `--help` and a man page.
  Tamlinux builtins all hand-roll option parsing; a shared
  usage-string convention would cut help drift. — consider (PH05,
  `getopts` extension; outside POSIX mode only).
- **Associative arrays and compound variables** (`x.a=1`): structured
  values in a Bourne syntax, without giving up byte pipes. Our
  associative arrays shipped in PH04; compound variables are the next
  step only if scripts demand them. — adopt (done, assoc arrays PH04
  0.3.0); consider (compound variables, future).
- **Floating-point arithmetic** in `$(( ))`. consider (future); POSIX
  needs integers only, and floating point has rounding traps, so it
  could never be default.
- **Loadable builtins.** Growth without recompiling the shell. A
  `/bin/sh` must always start even if a module is stale, so core stays
  compiled in. — reject (PH06; see `zsh.md`).
- **Discipline functions** (`x.get`, `x.set` run when a variable is read
  or set). — reject for now; powerful but rarely used, and they make
  every variable access a possible function call.

## Things to avoid

- **The sfio and AST libraries** under it. A large private runtime is the
  opposite of our dependency goal (C library + libtam only).
- **Behaviour that changed between ksh88, ksh93 and its forks.** Scripts
  "for ksh" mean different things; we follow POSIX and bash.
- **Taking code under EPL-2.0 without a licence decision.** It is a
  copyleft licence unlike tam-clam's GPL-3.0-or-later mix; ideas only
  until Fred rules otherwise.

## Where to look

- `https://github.com/ksh93/ksh`, `src/cmd/ksh93/`, README Policy
  section, `NEWS`.
