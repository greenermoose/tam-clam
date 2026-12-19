# AISH

*Source basis: Starter notes from CSV survey 2026-12-19 (secondary sources); check before acting*

## What it is

- **Language:** Rust. **License:** Apache-2.0 (per the CSV).
- **Scope:** A true shell replacement with a full PTY: ordinary
  shell lines run as shell; a `;` AI prefix sends the rest to a
  model. Risk grading with confirmation and optional sandboxing,
  model switching, and reusable "skills".
- **Status:** Active (AUR updated 2026-11-26, per the CSV);
  needs API/model configuration.

## Ideas worth taking

- **An explicit prefix keeps AI out of the common path.** consider
  (PH05, editor-only): if tam-clam ever grows a user-driven
  suggestion key, it must be as deliberate as this prefix — a
  mnemonic key chord, never a mode the typist falls into.
- **Risk grading + confirmation before execution.** adopt as a
  principle (PH05): generated text is shown, graded by what it
  would do, and runs only on the user's explicit accept — the
  same discipline as our `lint` warnings, applied to suggestions.
- **Model switching and skills.** reject in the core: provider
  choice is a `tam-*` helper's configuration (see `mods.md`,
  `llm.md`), never shell state.

## Things to avoid

- **A network-dependent shell.** reject: tam-clam is offline,
  deterministic and fast; a prompt that waits on a service
  cannot be `/bin/sh` (PH06) and must not slow the common path.
- **Sandboxing as a fig leaf.** A sandboxed agent inside the
  login shell still spends the user's trust; prefer no agent.

## Where to look

- CSV: https://github.com/AI-Shell-Team/aish/
