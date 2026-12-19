# Open Interpreter

*Source basis: Starter notes from CSV survey 2026-12-19 (secondary sources); check before acting*

## What it is

- **Language:** Rust current; Python classic (conflicting era
  sources in the CSV — verify before citing either).
  **License:** Apache-2.0 current; AGPL classic (partial).
- **Scope:** A natural-language computer-use agent: it writes
  and runs Python/JS/shell code blocks to do the task, with
  approve-before-run per block and an experimental safe mode.
- **Status:** Active, rewritten 2026 (secondary, per the CSV).

## Ideas worth taking

- **Approval per code block.** adopt as a principle (PH05):
  generated code is executed block by block on the user's say-
  so, never as one unreviewed script — the agent-scale form of
  `ai-shell.md`'s Run/Revise/Cancel.
- **Show the code before the run.** adopt (PH05): the block is
  the plan; if the user cannot read what will execute, nothing
  executes. This is lint-before-run thinking (PH02) generalised.

## Things to avoid

- **A general computer-use agent as a shell feature.** reject:
  writing arbitrary programs and running them is a different
  product from a POSIX shell; scope confusion here is how a
  login shell becomes an unattended code runner.
- **Unverifiable version/licence churn.** reject as a source:
  the CSV's conflicting Rust/Python + Apache/AGPL records must
  be settled from the repo before any fact is quoted from it.

## Where to look

- CSV: https://github.com/OpenInterpreter/open-interpreter
