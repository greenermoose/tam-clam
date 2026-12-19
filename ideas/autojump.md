# autojump
*Starter notes from CSV survey 2026-12-19. Check against source before acting.*

## What it is

Python plus shell wrappers, GPL-3.0-or-later (CSV: Verified; licence detected Other in CSV scan — take GPL per CSV). Not a shell; a tool that wraps or extends a shell — the original learning `cd`: a `j`/`jo` wrapper learns visited dirs (weight by use), `j foo` jumps to best partial match, completions list candidates. Predecessor to zoxide (zoxide README: inspired by z and autojump).

## Ideas worth taking

- **Learned directory database with partial-match jump** — **consider (PH05/future)** as the simple baseline under zoxide.md's frecency (synthesis §5 location-mode). If tam-clam builds ranking, start here: count+recency, prune missing paths, explicit command name.
- **`j` completion listing candidates** — feeds `.comp`/menu design (PH03). **consider** with the jump feature.

## Things to avoid

- **GPL-3.0 code** — ideas only, never copy code into tam-clam (UPSTREAM/COPYRIGHT rule). reject code reuse.
- **Python helper invoked on every `cd`** — fork+dep per directory change. reject as component; C-builtin only if ever built.
- **Wrapper shadowing `cd`** — same PH06 objection as zoxide. reject shadowing.

## Where to look

- https://github.com/wting/autojump — README, `bin/autojump` weighting code (read for algorithm shape only, GPL).
