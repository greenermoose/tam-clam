# Amazon Q Developer CLI / Kiro CLI

*Source basis: Starter notes from CSV survey 2026-12-19 (secondary sources); check before acting*

## What it is

- **Language:** Rust, TypeScript autocomplete (per the CSV).
  **License:** MIT/Apache dual for the open Q CLI; Kiro closed.
- **Scope:** AWS's agentic CLI (acquired from Fig): IDE-style
  autocomplete and ghost suggestions, natural-language-to-bash
  translation, and `q chat` with permissioned tool use.
- **Status:** Open Q CLI unmaintained except critical fixes;
  Kiro is the closed successor (parity partial, per the CSV).

## Ideas worth taking

- **Separable layers: ghost text, translation, chat agent.**
  consider (PH05): judged separately, ghost suggestions in the
  editor (typed acceptance, cf. fish autosuggest, PH03 done)
  are a different risk from NL-to-command generation; do not
  let one approve the other by association.
- **Permissioned chat tools.** consider as a study (PH05):
  per-tool permissions are the same scoped-approval idea as
  `copilot-cli.md`, independently arrived at — evidence it is
  the industry's settled minimum, not a feature to skip.

## Things to avoid

- **Open-to-closed bait.** reject as a dependency: a codebase
  that can be closed by its owner is not a foundation; Tamlinux
  builds only from pinned sources it can keep (D200/D276 spirit).
- **AWS cloud dependence and telemetry-shaped defaults.**
  reject: offline core, no account, no service in the path.
- **Ghost text that accepts by accident.** reject: suggestion
  acceptance must be a deliberate mnemonic keypress (PH03),
  never Tab-drift into running generated text.

## Where to look

- CSV: https://github.com/aws/amazon-q-developer-cli
