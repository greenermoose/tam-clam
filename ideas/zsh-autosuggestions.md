# zsh-autosuggestions
*Starter notes from CSV survey 2026-12-19. Check against source before acting.*

## What it is

Shell (zsh), MIT (CSV: Partial individual; zsh-users). Not a shell; a tool that wraps or extends a shell — a ZLE plugin porting fish-style ghost-text suggestions: history/completion suggestion shown dimmed, accepted with a dedicated key. Integrates by hooking ZLE redraw/widget machinery. Prior art for tam-clam: fish.md already credits the same idea to fish.

## Ideas worth taking

- **Ghost text with explicit accept, clearly unaccepted** — **done (PH03, 0.2.4)**: `tc_suggest_history` in `src/edit/highlight.c`, dimmed, Right accepts, `TAM_CLAM_SUGGEST` toggles it. This file records independent prior art.
- **Only suggest what would still work** (path exists etc.) — **done/adopted (0.2.4)** from fish; keep validation when tuning in PH05.
- **Disableable without uninstalling** — **done**: env toggle; keep in `help`.

## Things to avoid

- **ZLE widget layering and redraw hooks** — tam-clam editor is in-process C; no widget stack to port. reject as implementation.
- **Strategies fetching completions asynchronously** — background work forbidden. reject.

## Where to look

- https://github.com/zsh-users/zsh-autosuggestions — README, `src/strategies/`. Starter notes.
