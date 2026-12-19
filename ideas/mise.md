# mise
*Starter notes from CSV survey 2026-12-19. Check against source before acting.*

## What it is

Rust, MIT (CSV: Verified; principal Jeff Dickey/jdx). Not a shell; a tool that wraps or extends a shell — a dev-tool/version manager (asdf successor): declarative `mise.toml` tools/env/tasks, directory activation via shell hook, editor/CI integration. Note per tamlinux AGENTS: mise is already Fred's tool for user-local agent CLIs — that is outside tam-clam and does not make it a tam-clam component.

## Ideas worth taking

- **Declarative per-project env/tool file (`mise.toml`) shown in one place** — **consider as documentation lesson only (future)**: if tam-clam ever documents project setup, prefer one visible file over hook side-effects. No execution model taken.
- **Directory activation that is explicit and inspectable** (`mise env`, status commands) — reinforces direnv caution: state must be queryable (`cd` effects visible via the prompt/rc).

## Things to avoid

- **Rust binary managing toolchains/network installs from inside the shell hook** — network, downloads, PATH rewriting, shims. Violates no-network/libc-only. reject for tam-clam.
- **Task runner + env manager + version manager in the shell startup path** — startup cost and sprawl; scripts would depend on it. reject.
- **Auto-activation on entering a directory** — same trust problem as direnv, larger. reject.

## Where to look

- https://github.com/jdx/mise — README, `mise.toml` schema docs. Keep separate from tam-clam's dependency rules.
