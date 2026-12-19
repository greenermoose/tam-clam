# gsh

*Source basis: Starter notes from CSV survey 2026-12-19 (secondary sources); check before acting*

## What it is

- **Language:** Go. **License:** GPL-3.0 (partial, per the CSV).
  Kun Chen and contributors.
- **Scope:** A self-described POSIX generative shell: the model
  proposes the next command; `#` opens agent chat with MCP;
  agentic scripting composes model steps; local Ollama or
  remote providers. Early development, breaking changes.
- **Status:** Early/buggy (per the CSV); telemetry present.

## Ideas worth taking

- **POSIX-compatible surface, generation as a feature.** consider
  (PH05, as a cautionary reference): gsh aims at the same core
  constraint Fred set — a real POSIX shell with generation
  bolted on — which makes it the closest comparison if a
  helper is ever prototyped beside tam-clam.
- **Local model support (Ollama).** consider only outside the
  core (PH05): local inference is the only generation mode
  compatible with an offline shell, and still optional.

## Things to avoid

- **Telemetry in a login shell.** reject absolutely: no phoning
  home from anything Fred types into; silent egress is a
  disqualifier, not a settings page.
- **AI-native scripting as the core language.** reject: scripts
  must be deterministic and runnable with no model present
  (PH06 `/bin/sh`); a script that needs an LLM to proceed is
  not a script, and `set -e`/lint discipline cannot save it.
- **Early-development churn.** reject as a dependency: breaking
  changes and bugs in a shell are data-loss-shaped (synthesis §1).

## Where to look

- CSV: https://github.com/atinylittleshell/gsh
