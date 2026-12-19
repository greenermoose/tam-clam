# posh

*Source basis: CSV survey 2026-12-19, checked against primary repo/docs 2026-12-19.*

## What it is

- **Language:** C. **License:** GPL-3.0-or-later per the CSV (marked
  partial); the Salsa project page shows "GNU GPLv3". Principal
  developer: Debian project; clint. Maintained; 0.14.6 in our sources.
  Repo: `https://salsa.debian.org/clint/posh` ("Policy-compliant
  ordinary shell").

## Ideas worth taking

- **Strictness as a test oracle.** posh is pdksh deliberately stripped
  down until everything non-portable is gone, so that a script failing
  under posh is very likely using non-portable constructs. That is a
  ready-made PH06 tool: run the Tamlinux script corpus under posh,
  and every failure is a `/bin/sh` fitness bug in the script (or a
  posh gap to document). — adopt (PH06 corpus check; posh is not
  installed on this host today).
- **A lint mode with the same intent.** tam-clam's `--lint` (PH02
  0.1.5) already warns on legal-but-risky code without running it.
  posh shows the complementary runtime check: strict shell, real
  execution. Together they cover POSH-for-Tamlinux-scripts (CSV
  relevance) without one tool pretending to be the other. — adopt
  (done, lint PH02; PH06 posh corpus runs).
- **Intentionally missing features as a feature.** posh refuses whole
  categories (arrays, [[ ]], extensions) so its verdicts stay crisp.
  For PH06's "posix mode" we should be able to name the same refused
  list exactly, and test that scripts in that mode fail loudly rather
  than silently misbehave. — adopt (PH06 mode audit).
- **Debian policy as the spec.** posh's contract is a written policy
  for what `/bin/sh` scripts may assume, not any one shell's habit.
  Tamlinux needs the same one-page contract before PH06. — consider
  (PH06 docs).

## Things to avoid

- **Using posh as an interactive shell.** It is an oracle, not a daily
  shell; its stripped dialect would fight PH05 dogfooding.
- **Treating posh success as proof of portability.** It checks one
  dialect boundary (pdksh-minus-extensions); PH06 still needs the
  dash/bash/mksh/yash matrix in the PH02 spec suite.

## Where to look

- `https://salsa.debian.org/clint/posh` (`COPYING`, `history.c` changelog
  per the project page); Debian policy on `/bin/sh` scripts.
