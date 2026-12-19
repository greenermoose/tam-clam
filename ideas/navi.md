# navi
*Source basis: CSV survey 2026-12-19, checked against primary repo 2026-12-19.*

## What it is

Rust, Apache-2.0 (CSV: Verified). Not a shell; a tool that wraps or extends a shell — interactive cheatsheet browser/executor. Cheatsheets (shell-var placeholders, generated values, comments, dependencies) are browsed via fzf/skim; as a widget (`Ctrl+G`-style) the chosen command lands editable in the real history instead of invoking `navi`. README states maintenance mode (bug fixes, new features directed to ezlo).

## Ideas worth taking

- **Cheatsheet files with typed placeholders + suggested values** — **consider (PH05/future)**: fits tam-clam `help` (0.3.9) and future Tam Guide snippets: browse → fill args → command in line, editable, then executed only on Enter. Placeholders prompting beats memorised flags.
- **Widget mode keeps history honest** (real command recorded, not the browser) — **adopt principle (future)** for any in-shell picker: insert text, let the editor own it.
- **Cheatsheets as plain text files users can write/repo version** — **consider**: lines-with-comments format, no binary DB.

## Things to avoid

- **Rust binary + fzf dependency as core path** — reject as component (see fzf.md); picker must be tam-clam's own menu if built.
- **Auto-downloading cheatsheet repos on first run** — network/trust. reject; ship a small local set or none.
- **Maintenance-mode upstream** (README says so) — don't build on it; take format idea only.

## Where to look

- https://github.com/denisidoro/navi — README, `docs/cheatsheet/` syntax, widget docs. Note maintenance-mode notice.
