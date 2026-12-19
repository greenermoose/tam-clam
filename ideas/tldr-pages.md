# tldr-pages
*Starter notes from CSV survey 2026-12-19. Check against source before acting.*

## What it is

Markdown content, CC BY 4.0 pages / MIT scripts (CSV: split licence — not simply MIT, Verified point). Not a shell; a tool/framework that wraps or extends a shell only loosely — a content corpus: short, example-first command pages (`tldr git checkout`) with separate client programs. Integrates as help text beside completion/man pages, not in the editing loop.

## Ideas worth taking

- **Example-first, one-page-per-command help** — **adopt as content style (PH05/future)**: tam-clam `help` (0.3.9) entries and `.comp` side-docs should lead with 2–3 runnable examples, then flags. Cheap, no runtime cost.
- **Content separate from clients, translated corpus** — **consider (future)**: help text as data files next to completions, regenerated/none at runtime; attribution block required (CC BY).
- **Placeholders in examples (`{{file}}`)** — aligns with navi-style fill-in. **consider (future)** in `help` examples.

## Things to avoid

- **Vendoring CC-BY corpus without attribution** — licence hazard; UPSTREAM/COPYRIGHT discipline applies. reject blind copying.
- **A network client fetching pages at prompt time** — reject; offline files only.
- **Replacing man pages** — man remains canonical for flags; tldr-style is a front door only. reject as replacement.

## Where to look

- https://github.com/tldr-pages/tldr — `pages/`, contributing/style guide. Check split licence before reuse.
