# tree-sitter-bash

*Verified against the primary README (raw.githubusercontent.com/tree-sitter/tree-sitter-bash/master/README.md) fetched 2026-12-19: a Bash grammar for tree-sitter, referencing the Bash man page SHELL_GRAMMAR section, the POSIX shell spec, and mvdan/sh. Grammar-highlight queries and the heredoc scanner are from the CSV row, not the fetched README.*

## What it is

- **Language:** JavaScript grammar definition generating a C parser.
  **License:** MIT (CSV; verify before reuse).
- **Scope:** an incremental, error-tolerant concrete syntax tree for Bash,
  with highlight queries — built for editors, executes nothing.
- **Platform/status:** cross-platform editors; active 0.25.1 (CSV).

## Ideas worth taking

- **Error-tolerant incremental parsing for display:** the editor keeps a
  usable tree while you type broken code. consider (PH05) for `tam-last`/
  `tam-pane` highlighting of *other* shells' scripts; for tam-clam itself our
  highlighter already runs our real parser (done, PH03) and must never
  disagree with execution — so tolerance belongs in viewers, not the shell.
- **Highlight queries as data** (node patterns → scopes): consider (PH05)
  as the model for sharing highlighting rules between tam-clam and tam-last.
- **External scanner for heredocs:** the one place a grammar needs a
  hand-written lexer. adopt (PH06) as a checklist item — verify our heredoc
  handling against theirs in tests.

## Things to avoid

- **A generated-C grammar as tam-clam's parser.** reject (PH06); POSIX.1-2024
  correctness and clean diagnostics (done, PH02) outrank incremental editor trees.
- **Bash-only grammar silently applied to POSIX scripts.** reject; mark dialect.

## Where to look

- `https://github.com/tree-sitter/tree-sitter-bash` — `grammar.js`, `queries/highlights.scm`, heredoc scanner, corpus tests.
