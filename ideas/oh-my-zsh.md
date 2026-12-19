# Oh My Zsh
*Starter notes from CSV survey 2026-12-19. Check against source before acting.*

## What it is

Shell (zsh), MIT (CSV: Partial originator). Not a shell; a framework that wraps or extends a shell — zsh config framework: hundreds of plugins/themes, aliases, completions, auto-update. Integrates by sourcing a loader that loads enabled components at startup.

## Ideas worth taking

- **Catalogue discoverability** (named, listed components) — **consider (PH05)**: tam-clam's `help` (0.3.9) and completion listing already aim at this; a plain index of builtins/abbrs/completions beats a framework.
- **Enable/disable per component** — **done in spirit (PH03/PH04)**: highlight/suggest toggles, lazy `.comp` loading; keep granular and file-based.

## Things to avoid

- **Framework loader sourcing hundreds of files at startup** — slow start, opaque failures, update machinery mutating the user's config. reject; tam-clam startup must stay dash-like (synthesis §9).
- **Auto-update on shell start** — network in a shell. reject outright.
- **Theme/plugin sprawl and alias soup** — un-auditable config. reject; cautionary tale for PH05 dogfooding discipline.

## Where to look

- https://github.com/ohmyzsh/ohmyzsh — `oh-my-zsh.sh` loader, `plugins/`, `themes/`, templates. Starter notes; recheck before quoting counts.
