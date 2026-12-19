# GitHub Copilot CLI

*Source basis: Starter notes from CSV survey 2026-12-19 (secondary sources); check before acting*

## What it is

- **Language:** not disclosed (partial, per the CSV).
  **License:** proprietary/subscription (partial).
- **Scope:** GitHub's terminal agent: plan mode and an
  "Autopilot" mode, scoped tool approvals (e.g. allowing
  `shell(git log)` without prompting each time), sandboxing,
  and folder trust before it acts in a directory.
- **Status:** Active product. Docs, not a repo (per the CSV).

## Ideas worth taking

- **Scoped approvals, not blanket trust.** consider (PH05, as a
  study): approving a pattern once (`git log` yes, `rm` ask) is
  the mature form of confirmation; if any helper is ever kept,
  its approval should be per-pattern and revocable, in the open.
- **Folder trust as an explicit gate.** adopt as a principle
  (PH05): entering a directory must never silently widen what
  a tool may do there; trust is stated, shown, and removable.
- **Plan before Autopilot.** consider (PH05): show the plan,
  let the user edit it, then — and only then — act. Same rule
  as `ai-shell.md` and `shellgpt.md`, at agent scale.

## Things to avoid

- **The product itself.** reject: proprietary, subscription,
  cloud-dependent; nothing to build on, nothing to run offline,
  and no code to learn from beyond the approval model above.
- **Autopilot without a visible plan.** reject: background
  action the user cannot review line by line is the unsafe
  mode of `butterfish.md` with better branding.

## Where to look

- CSV: https://docs.github.com/en/copilot/concepts/copilot-surfaces/copilot-cli
