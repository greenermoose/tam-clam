# zsh-syntax-highlighting
*Starter notes from CSV survey 2026-12-19. Check against source before acting.*

## What it is

Shell (zsh), BSD-3-Clause (CSV: Partial individual; zsh-users; v0.8.0 reported). Not a shell; a tool that wraps or extends a shell — a ZLE plugin highlighting commands/paths/quotes/errors live as you type, using zsh's own parser state. Prior art alongside fish for tam-clam's 0.2.4.

## Ideas worth taking

- **Incremental validity feedback before Enter** (unknown command, bad quote, missing path) — **done (PH03, 0.2.4)**: tam-clam highlights from its *real* parser (`src/edit/highlight.c`), so it cannot disagree with execution — stronger than the plugin model.
- **Bounded work per keystroke with caching** — **done/consider (PH05)**: command-existence cache already; keep tuning it during dogfood, never fork/thread per key.
- **`TAM_CLAM_HIGHLIGHT` off-switch** — **done**; keep documented.

## Things to avoid

- **Shell-function highlighter on top of ZLE redraw** — layering tam-clam doesn't need. reject as implementation; design record only.
- **Colour-only signalling with no text alternative** — errors must also read in plain VT/logging contexts. reject colour-only.

## Where to look

- https://github.com/zsh-users/zsh-syntax-highlighting — README, `highlighters/`. Starter notes.
