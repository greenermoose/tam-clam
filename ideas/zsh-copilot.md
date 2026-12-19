# zsh-copilot

*Source basis: Starter notes from CSV survey 2026-12-19 (secondary sources); check before acting*

## What it is

- **Language:** Shell (a zsh plugin). **License:** MIT (partial,
  secondary, per the CSV). Myzel394.
- **Scope:** Press `Ctrl-Z` and the current line ("thought") is
  replaced in place by a model suggestion; a context toggle
  includes local state; OpenAI/Anthropic reached via `curl`/`jq`.
  The whole plugin is one readable script.
- **Status:** Active (secondary, Jan 2026, per the CSV).

## Ideas worth taking

- **One readable script, auditable by eye.** adopt as a standard
  (PH05): whatever Fred reads before enabling a helper should
  be short enough to read — this plugin's single-script shape
  is the auditability bar, and tam-clam's own hooks stay that
  plain (cf. `es.md`'s warning against hook-everything).
- **In-place replacement on a deliberate key.** consider (PH05,
  editor-only): replacing the line buffer on one mnemonic chord,
  where the result is then edited and run by Enter, is the
  safest UX in this whole category (cf. `shellgpt.md`).
- **A context toggle the user controls.** adopt the principle
  (PH05): context inclusion is a visible switch, defaulting off;
  the CSV notes this plugin's context defaults on — we invert it.

## Things to avoid

- **`curl`/`jq` to a cloud API from inside the prompt.** reject
  for the core: network in the input path destroys determinism
  and speed; a helper doing this stays external and optional.
- **`Ctrl-Z` as our key.** reject the binding: tam-clam has its
  own mnemonic keys (PH03) and `Ctrl-Z` already means suspend.

## Where to look

- CSV: https://git.myzel394.app/Myzel394/zsh-copilot.git (Gitea
  canonical, per the CSV).
