# ai-shell

*Source basis: CSV survey 2026-12-19 plus primary README fetched
2026-12-19 (github.com/BuilderIO/ai-shell); check before acting*

## What it is

- **Language:** TypeScript (Node). **License:** MIT (per CSV).
- **Scope:** A generator inspired by GitHub's Copilot X CLI:
  `ai <prompt>` returns a script plus a numbered explanation,
  then a Run / Revise / Cancel choice. Chat mode converses;
  silent mode skips explanations. OpenAI key by default,
  custom endpoint configurable.
- **Status:** Not archived; activity partial (per the CSV).

## Ideas worth taking

- **Script + explanation + Run/Revise/Cancel.** adopt as the
  pattern (PH05): this is the clearest small statement of
  explanation-before-execution with a real revise step — the
  user can send the suggestion back instead of merely refusing.
- **Silent mode as an explicit opt-in.** consider (PH05): if a
  helper ever skips explanations, it must be a saved, visible
  user preference — never a default, never silent about being
  silent (contrast `shell-genie.md`).

## Things to avoid

- **Node/npm runtime and a hosted key by default.** reject for
  the core: no network service, no package-manager runtime in
  the shell's own binary; helpers stay outside and optional.
- **Prompt quoting hazards passed to the user.** The README's
  warning to quote prompts against shell metacharacters is a
  smell: a helper whose input fights the shell grammar loses.
  reject that shape; feed prompts through our editor, not argv.

## Where to look

- CSV/primary: https://github.com/BuilderIO/ai-shell (README:
  usage dialog, chat/silent modes, endpoint config).
