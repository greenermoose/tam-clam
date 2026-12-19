# ShellGPT (sgpt)

*Source basis: CSV survey 2026-12-19 plus primary README fetched
2026-12-19 (github.com/TheR1D/shell_gpt); check before acting*

## What it is

- **Language:** Python. **License:** MIT (per the CSV; README
  confirms pip install and OpenAI default, Ollama optional).
- **Scope:** A generator, not a shell: `sgpt --shell` turns a
  sentence into one command, aware of OS and `$SHELL`, then
  offers `[E]xecute, [D]escribe, [A]bort`. Plain mode answers
  questions and accepts stdin (pipes, here-docs). Roles, chats
  and a REPL are included; a hotkey can inject into the shell
  input line (per the CSV).
- **Status:** Active (secondary, per the CSV).

## Ideas worth taking

- **Describe before you execute.** adopt as a principle (PH05):
  the E/D/A triad — run, explain, abort — is the minimal safe
  grammar for any suggested command; explanation first, user's
  keypress second, execution last.
- **Inject into the input line, edit before Enter.** consider
  (PH05, editor-only): a suggestion that lands in the line
  buffer where the user can edit and re-read it beats one that
  runs directly; this is the safest shape an AI helper can take.
- **OS/shell-aware generation.** consider (PH05): context such
  as distro and shell belongs in the prompt a helper sends —
  and must be visible to the user (see `butterfish.md`).

## Things to avoid

- **Python + cloud API in the shell path.** reject for the core:
  C17 + libtam only, offline; sgpt itself is at most an external
  `tam-*`-style helper Fred invokes deliberately.
- **Executing our own suggestion unedited.** reject: E must
  mean "put it in my line", not "run it behind my back".

## Where to look

- CSV/primary: https://github.com/TheR1D/shell_gpt (README:
  `--shell` mode, stdin use, Ollama wiki note).
