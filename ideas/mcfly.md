# McFly
*Source basis: CSV survey 2026-12-19, checked against primary repo 2026-12-19.*

## What it is

Rust, MIT (CSV: Verified; 0.9.4 reported, README seeks co-maintainers). Not a shell; a tool that wraps or extends a shell — replaces `Ctrl+R` history search with a full-screen ranked search. Shell hook appends exit status/timestamp/cwd to its SQLite DB while maintaining the normal history file; a small neural net ranks by cwd, preceding commands, frequency, recency, past McFly picks, and exit status.

## Ideas worth taking

- **Explainable context signals for ranking** (cwd match, recency, frequency, exit status, preceding-command context) — **consider (PH05/future)**: implement as a transparent scoring function over tam-clam's append-only records (0.2.1 already has timestamps; add cwd/exit/duration if PH05 needs it). Show *why* in search UI if built.
- **Keep the plain history file authoritative** so uninstalling loses nothing — **adopt/done**: tam-clam has only the plain file. Good guardrail against any future search feature.
- **Scrub/delete a history item** — **consider (PH05)**: a `history`-adjacent erase for secrets/mistakes, local file edit only.

## Things to avoid

- **Neural network ranking** — opaque, model file, untestable determinism; a shell must be reproducible. reject the NN; keep explainable weighted signals.
- **SQLite + Rust binary hooked into every prompt/command** — dependency + fork cost. reject as component.
- **Replacing Ctrl+R wholesale** — tam-clam keys are mnemonic/own (ROADMAP); augment its Ctrl+F search instead. reject key takeover.

## Where to look

- https://github.com/cantino/mcfly — README prioritisation list, `src/` trainer/UI. Use signal list as checklist.
