# Yai

*Source basis: Starter notes from CSV survey 2026-12-19 (secondary sources); check before acting*

## What it is

- **Language:** Go. **License:** MIT (per the CSV). ekkinox
  (Jonathan Vuillemin).
- **Scope:** An assistant TUI that builds shell commands from
  natural language and runs them, aware of OS, distro, shell
  and editor, with REPL/chat modes. The API key is kept in its
  config file.
- **Status:** Archived (per the CSV).

## Ideas worth taking

- **An environment-context checklist.** consider (PH05): OS,
  distro, shell and `$EDITOR` are exactly the facts any helper
  prompt should disclose — visible to the user, editable, and
  never guessed silently. Copy the checklist, not the tool.
- **Build, then run, as two shown steps.** adopt as principle
  (PH05): the command is displayed as a built artefact first;
  running is a separate, subsequent user act (cf. `shellgpt.md`).

## Things to avoid

- **API key in a casual config file.** reject: secrets handling
  in a shell-adjacent tool must be at least as careful as our
  `--private` history mode (PH03); plaintext convenience keys
  are how credentials end up in dotfile backups.
- **An archived TUI as a daily driver.** reject as a dependency:
  reference only; a TUI also fights our line-editor key model
  (PH03, mnemonic keys, no foreign bindings).

## Where to look

- CSV: https://github.com/ekkinox/yai
