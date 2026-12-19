# carapace
*Source basis: CSV survey 2026-12-19, checked against primary repo 2026-12-19.*

## What it is

Go, Apache-2.0 (CSV: Partial — core vs `carapace-bin` spec repo). Not a shell; a tool/framework that wraps or extends a shell — a multi-shell completion library/generator. One completion spec (Go/cobra callbacks, lazy/async values, bridges to other completers) is rendered to bash/zsh/fish/elvish/nushell/powershell/etc. A separate `carapace-bin` carries hundreds of specs.

## Ideas worth taking

- **One shell-neutral completion spec model, rendered per shell** — **adopt the model (PH05/future)**: facts about flags/subcommands/files once, then tam-clam's `.comp` files are that rendering. tam-clam's declarative `<cmd>.comp` (0.2.3, man-page generator 0.3.4) is already the local instance; keep format small and inspectable.
- **Callback/dynamic values** (`--flag <file-from-stdin>`, lazy generation) — **consider (future)**: a `.comp` escape hatch naming a command to run for candidates, bounded and synchronous. No async (no threads/timers rule).
- **Bridges between completion systems** (e.g. reuse bash-completion) — **consider (PH06)**: synthesis §7 already notes `complete -F` reuse as a consideration; bridge narrowly, not a framework.
- **Lazy loading + caching of specs** — **done (PH03, 0.2.3)**: `.comp` files load only when needed.

## Things to avoid

- **Go binary as a runtime component / cobra dependency** — violates libc+libtam-only. reject as dependency; spec model is the takeaway.
- **600-spec sprawl and async completion** — background work, stale caches. reject; generate from man pages instead (0.3.4).
- **Experimental shells/cmd/tcsh targets** — breadth over depth. reject.

## Where to look

- https://github.com/carapace-sh/carapace (core), carapace-bin (specs), docs at carapace-sh.github.io/carapace — spec/callback/cache docs.
