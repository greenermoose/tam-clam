# Bash-it
*Starter notes from CSV survey 2026-12-19. Check against source before acting.*

## What it is

Shell (bash), MIT (CSV: Partial, no single principal). Not a shell; a framework that wraps or extends a shell — bash framework: aliases/completions/plugins/themes with enable/disable commands and install script.

## Ideas worth taking

- **Component manager without mandating the whole framework** (enable one completion/alias set) — **consider (PH05)**: tam-clam equivalents are `abbr` (0.3.4), lazy `.comp` files, `help` index; a `tam-clam`-native list/enable for those files is enough, no separate manager.
- **Discoverable component names** — supports `help`-first design. **done (PH04, 0.3.9)** in part.

## Things to avoid

- **Installer mutating dotfiles + component symlinks everywhere** — tam-clam config is Fred's `~/.rc`; no installer rewrites it. reject.
- **Framework load order/plugin globals** — namespace pollution, hard to lint (tam-clam has `--lint`, 0.1.5). reject model.
- **Bash-only assumptions** — irrelevant to POSIX core. reject.

## Where to look

- https://github.com/Bash-it/bash-it — `bash_it.sh`, `components/`, enable/disable commands. Starter notes.
