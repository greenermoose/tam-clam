# Warp

*Source basis: CSV survey 2026-12-19 plus primary README fetched
2026-12-19 (github.com/warpdotdev/warp); cloud/BYOK details
secondary, check before acting*

## What it is

- **Language:** Rust. **License:** AGPL-3.0, UI framework MIT
  (per the primary README).
- **Scope:** Not a shell but an agentic development environment
  born out of the terminal: structured input with a real editor,
  output grouped into blocks, a built-in coding agent plus
  bring-your-own CLI agents. The open repo is the client;
  Warp's own agent workflows run its Factories.
- **Status:** Active; client opened 2026 (secondary, per CSV).

## Ideas worth taking

- **Blocks: output grouped by command, addressable as units.**
  consider (PH05, tam-last/tam-pane side, not the core shell):
  a terminal-side transcript grouped per command aids reading
  back a long dogfooding session; the shell itself still emits
  a byte stream.
- **A real editor for the input line, not a tty afterthought.**
  adopt (PH03, done): our libtam line editor is this idea at
  text-VT scale — mnemonic keys, highlighting, no GPU.
- **Plan/spec before an agent acts** (ready-to-spec labels).
  consider (PH05): explanation-before-execution for any
  suggested command; the plan is shown, the user edits, then
  Enter runs it.

## Things to avoid

- **Heavyweight GPU terminal as the shell's home.** reject:
  tam-clam must run on a text VT and old laptops; Electron/GPU
  weight is a non-starter for the core (see `wave-terminal.md`).
- **Cloud agent dependence and account walls.** reject: offline,
  deterministic, no service in the common path — ever.

## Where to look

- CSV/primary: https://github.com/warpdotdev/warp (README,
  LICENCE-AGPL/LICENCE-MIT split in the repo root).
