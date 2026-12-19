# Shell-AI (shai)

*Source basis: Starter notes from CSV survey 2026-12-19 (secondary sources); check before acting*

## What it is

- **Language:** Python. **License:** MIT (per the CSV). ricklamers.
- **Scope:** A generator (`shai`) that, given a sentence,
  suggests three candidate commands in a picker; a context flag
  adds local information; Azure OpenAI supported alongside
  OpenAI.
- **Status:** Inactive about 15 months (secondary, partial,
  per the CSV). Needs an OpenAI key.

## Ideas worth taking

- **Several candidates, user picks one.** adopt as a principle
  (PH05): offering three distinct commands for comparison
  reduces blind trust in a single generation — the picker is
  confirmation with alternatives, and the unchosen two teach
  the user what the difference would have been.
- **Context only when flagged.** consider (PH05): extra local
  context sent to a model should be an explicit flag the user
  raises, not ambient capture (see `zsh-copilot.md`'s default).

## Things to avoid

- **An inactive upstream as a tool.** reject as a dependency:
  design reference only, like `mods.md`; never fixture daily
  work on a dead generator.
- **Picker as a rubber stamp.** reject the degenerate form:
  if all three candidates run on one keypress habit, choice
  has become ceremony; the chosen line still goes through the
  editor and Enter (PH03/PH05).

## Where to look

- CSV: https://github.com/ricklamers/shell-ai
