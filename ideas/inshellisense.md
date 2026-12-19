# Inshellisense
*Starter notes from CSV survey 2026-12-19. Check against source before acting.*

## What it is

TypeScript, MIT (CSV: Partial engineer; Microsoft). Not a shell; a tool that wraps or extends a shell — IDE-style autocomplete for shells: a PTY wrapper + Node runtime serving a dropdown (description, docs links, history) from 600+ Fig-style completion specs, for bash/zsh/fish/powershell.

## Ideas worth taking

- **Completion-with-descriptions corpus** (each candidate carries a one-line explanation) — **consider (future)**: `.comp` files could grow optional description text shown in tam-clam's menu (PH04) — data only, no server. Spec freshness burden noted below.
- **Specs as reusable data across shells** — same lesson as carapace.md (see there); tam-clam rendering stays its own `.comp`.

## Things to avoid

- **Node runtime + PTY proxy wrapping every command** — heavyweight, breaks job control/signals/transparency, violates libc-only. reject outright.
- **Spec corpus maintained elsewhere, silently stale** — wrong completions worse than none; tam-clam generates from local man pages (0.3.4). reject dependency.
- **IDE dropdown model as the default editor UI** — conflicts with mnemonic-key editor and VT use. reject as default; menu already exists in small form.

## Where to look

- https://github.com/microsoft/inshellisense — README, spec format docs. Starter notes; check spec provenance/licence before any reuse.
