# llm

*Source basis: Starter notes from CSV survey 2026-12-19 (secondary sources); check before acting*

## What it is

- **Language:** Python. **License:** Apache-2.0 (partial,
  secondary, per the CSV). Simon Willison.
- **Scope:** A pipeline-shaped LLM CLI: prompt + stdin in,
  reply out; chat logs, embeddings, structured output, a plugin
  system for providers/models, and every prompt/response stored
  in a SQLite log.
- **Status:** Active (per the CSV). Needs keys or a local plugin.

## Ideas worth taking

- **An audit log of prompts and replies.** consider (PH05,
  helper-only): a queryable local record of what was sent and
  returned is the honest version of Butterfish's transparency
  (`butterfish.md`) — provenance you can inspect after the fact.
- **Plugins for providers, a small core.** consider (PH05):
  provider churn stays outside the tool; the core contract is
  stdin → prompt → stdout, which is synthesis §10-compliant.

## Things to avoid

- **Python runtime and SQLite in the shell binary.** reject for
  the core (C17 + libtam only); at most an external helper Fred
  installs knowingly, never a build dependency of tam-clam.
- **Embeddings/structured-output machinery as shell features.**
  reject: typed pipelines are synthesis §10's rejected structured
  data; bytes in, bytes out, or the helper stays outside.

## Where to look

- CSV: https://github.com/simonw/llm
