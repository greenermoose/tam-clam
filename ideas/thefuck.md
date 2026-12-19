# thefuck
*Starter notes from CSV survey 2026-12-19. Check against source before acting.*

## What it is

Python, MIT (CSV: Partial real name; 3.32/2022, inactive/slow). Not a shell; a tool that wraps or extends a shell — corrects the previous failed command (`sudo`, typoed subcommand, wrong branch…) via a rule engine; an alias/function reruns a candidate fix after user confirmation. Integrates by reading last command/exit from shell history.

## Ideas worth taking

- **Explicit confirm-before-rerun of a corrected command**, landed editable in the line — **consider (PH05/future)** as tam-clam's own `fix`-style idea: zsh `CORRECT` is already a consideration (zsh.md/synthesis §5); thefuck adds rule examples (missing `sudo`, `git chekout`). Must be opt-in, local rules only, never auto-execute.
- **Extensible named rules, one reason each** — **consider**: if built, each rule prints *why* (`no-such-command: missing-sudo`) and can be disabled by name; fits `--lint` spirit (0.1.5).

## Things to avoid

- **Python process reading/rewriting shell state from outside** — dependency, latency, history-format coupling. reject as component.
- **Auto-applying fixes / profanity-branded default UX** — rejects on safety and naming (CSV: name unsuitable). reject.
- **Rule sprawl guessing at intent** — wrong fix worse than error + caret error (fish lesson, adopt P2). reject open-ended rules.

## Where to look

- https://github.com/nvbn/thefuck — `thefuck/rules/`, README rule list. Starter notes; treat as rule-examples catalogue only.
