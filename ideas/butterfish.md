# Butterfish

*Source basis: CSV survey 2026-12-19 plus primary README fetched
2026-12-19 (github.com/bakks/butterfish); check before acting*

## What it is

- **Language:** Go. **License:** MIT (README badge).
- **Scope:** A wrapper around your real shell (bash/zsh) with AI
  superpowers: a line starting with a capital letter prompts the
  LLM with shell history as context; `@` requests exactly one
  command; `!` enters agent mode and `!!` an unsafe auto-execute
  mode. Also usable as `prompt`/`gencmd` subcommands. OpenAI-
  compatible/local endpoints supported, tuned for OpenAI.
- **Status:** Active, by bakks (Peter Bakkum).

## Ideas worth taking

- **Prompt transparency: show exactly what history/context would
  be sent** (its `History`/`Status` commands, `--verbose` full
  prompts). consider (PH05): any future suggestion feature in
  tam-clam must be inspectable the same way — the user sees the
  context, or there is no feature.
- **One command vs. agent vs. chat as distinct prefixes.** consider
  (PH05, editor-only): the `@`/`!`/capital distinction is a good
  grammar for intent levels, provided execution always waits for
  the user's Enter in the real editor.
- **A wrapper, not a replacement shell.** adopt as precedent
  (decided): AI assistance, if any, lives outside the POSIX
  core, wrapping or alongside it — never inside `/bin/sh`.

## Things to avoid

- **Unsafe (`!!`) auto-execution.** reject outright: no mode may
  run model output without the user reading it in the input line.
- **History shipped to a cloud model by default.** reject: the
  core is offline; any helper must default to local/no-send and
  say plainly what leaves the machine.

## Where to look

- CSV/primary: https://github.com/bakks/butterfish (README:
  Shell Mode reference, Agent Mode, Prompt Library).
