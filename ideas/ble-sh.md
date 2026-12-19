# ble.sh

*Starter notes from CSV survey 2026-12-19. Check against source before acting.*

## What it is

Pure Bash, BSD-3-Clause (CSV: Partial real name — author is a handle). Not a shell; a framework that wraps or extends a shell — it replaces bash's Readline inside bash itself: line editor, highlighting, autosuggestions, completion, vi/emacs widgets, hooks, multiline editing. It integrates by being sourced and taking over the editing loop.

## Ideas worth taking

- **Separable line-editor widget API** (named, rebindable actions) — **done (PH03, 0.2.0)**: tam-clam's editor actions are named from the start (zsh-widget lesson, synthesis §5). ble.sh is prior art confirming the shape.
- **Highlighting/suggestions/multiline from the real parser** — **done (PH03, 0.2.4)** in tam-clam's `src/edit/highlight.c`; no new work.
- **Candela/latency menus and incremental redraw discipline** — **consider (PH05)** only as perf lessons: bounded work per keystroke, cached command-existence checks (already tam-clam's approach).
- **User key bindings to shell functions** — **done (PH03)** idea-level; keep to mnemonic names per Fred's 2026-11-17 decision.

## Things to avoid

- **Implementing the editor in shell code on top of Readline** — layers, latency, quoting hazards; tam-clam's editor is C on `libtam` by design. reject as model.
- **Taking over readline/vi compatibility** — vi mode is explicitly out (ROADMAP Decided). reject.
- **Whole-framework sourcing at startup** — slow start hurts dash-like startup goal (synthesis §9). reject.

## Where to look

- https://github.com/akinomyoga/ble.sh — `ble.sh`, `lib/` widgets, docs on keymap/highlight. Licence BSD-3 per CSV; verify before quoting author identity.
