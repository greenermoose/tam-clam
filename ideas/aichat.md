# AIChat

*Source basis: Starter notes from CSV survey 2026-12-19 (secondary sources); check before acting*

## What it is

- **Language:** Rust. **License:** MIT or Apache-2.0 (per CSV).
- **Scope:** An LLM CLI billed as a shell assistant: 20+
  providers including local Ollama, a REPL with completion and
  history, roles, RAG and MCP support. It is a chat client with
  shell-command modes, not a shell.
- **Status:** Active (per the CSV). Most providers need keys.

## Ideas worth taking

- **Provider abstraction with a local option.** consider (PH05,
  helper-only): if Fred ever keeps an LLM helper, one small
  tool speaking to Ollama/OpenAI-compatible endpoints — chosen
  by the user, defaulting to local — is the shape to copy.
- **REPL completion/history reuse.** reject as a model: our
  editor already completes from history (PH03); a second REPL
  with its own history teaches the user two shells' worth of
  keybindings for one task.

## Things to avoid

- **Scope sprawl (RAG, MCP, roles) in one client.** reject for
  anything emoting the name `tam-`: each capability is its own
  small tool or it does not exist; the core shell gains nothing.
- **Cloud-by-default provider list.** reject: offline and
  deterministic applies to every Tamlinux binary, helpers
  included, unless Fred configures a service himself.

## Where to look

- CSV: https://github.com/sigoden/aichat
