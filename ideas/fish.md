# fish

*Source basis: read from source 2026-11-17 (`UPSTREAM.md`:
`~/Code/fish` commit `f0d874a`, fish 4 in Rust; clone also at
`~/Code/cf-shells/fish`). CSV survey 2026-12-19 agrees. Ideas
only, never code: GPL-2.0-only cannot combine with tam-clam's
GPL-3.0-or-later.*

## What it is

- **Language:** Rust since fish 4.0 (was C++). **License:**
  GPL-2.0-only.
- **Scope:** the "friendly interactive shell" for Linux/macOS/BSD;
  mature 4.x. Not POSIX: its own, cleaner, discoverable language. Its
  interactive design is still the benchmark for defaults that work with
  no config file.

## Ideas worth taking

- **Autosuggestions:** dim history suggestion as you type, Right
  accepts, offered only when it would still work (e.g. named path exists)
  (`src/reader/`, `autosuggest_validate_from_history`). adopt (done,
  PH03 0.2.4).
- **Syntax highlighting from the real parser**
  (`src/highlight/highlight.rs`, `highlight_shell`): unknown commands
  red before Enter, existing paths underlined (`file_tester.rs`). adopt
  (done, PH03 0.2.4); our highlighter runs our own parser, so it can
  never disagree with what will run.
- **Errors showing the line with a caret** under the problem
  (`ParseError::describe`, `src/parse_constants.rs`). adopt (done, PH02).
- **Abbreviations** (`src/abbrs.rs`): `gco` expands in the line on
  Space, so history shows the real command. adopt (done, PH04 0.3.4,
  `src/abbr.c`); better than aliases interactively.
- **Completions from man pages**
  (`share/tools/create_manpage_completions.py`) plus ~1,100 per-command
  files in `share/completions/`, loaded on demand. adopt (done, PH03
  0.2.3 and PH04 0.3.4 `tools/tam-clam-gen-comp`).
- **Up/Down history search by typed prefix, and `--private` mode**
  with no history. adopt (done, PH03 0.2.1).
- **`$status` and `$pipestatus`** per pipeline element. adopt
  `PIPESTATUS` with bash's name (done, PH04).
- **`fish_indent` formatter** (`src/bin/fish_indent.rs`). consider
  (future): needs a lossless tree keeping comments/layout; not built in
  `src/`.
- **Script tests with `# CHECK:` expected output**
  (`tests/checks/*.fish`, littlecheck) and PTY interactive tests
  (`tests/pexpects/`). adopt (done, PH03): our PTY tests are in C.
- **Sensible defaults, no config file.** adopt (done, PH03).
- **`posix_spawn` where possible** (`src/fork_exec/spawn.rs`). consider
  (PH06), with dash's `vfork` idea.

## Things to avoid

- **A non-POSIX language** (reject): fish cannot run sh scripts,
  so it is never `/bin/sh`; Fred chose a POSIX.1-2024 core.
- **Universal variables** shared live via a watched file
  (`env_universal_common.rs`). reject: file watching/notifier conflicts
  with no threads/timers/polling.
- **Background threads** for highlighting/completion (`src/threads/`,
  `src/reader/iothreads.rs`). reject: cached bounded checks instead.
- **Web config tool** (`fish_config`). reject: needs Python/browser;
  no Python in Tamlinux repos.

## Where to look

- CSV repo: https://github.com/fish-shell/fish-shell —
  `src/reader/reader.rs`, `src/highlight/`, `src/history/`,
  `src/abbrs.rs`, `src/parse_constants.rs`, `share/completions/`,
  `share/tools/create_manpage_completions.py`, `tests/checks/`,
  `tests/pexpects/`.
- Local clones read 2026-11-17: `~/Code/fish` (commit `f0d874a` per
  `UPSTREAM.md`), `~/Code/cf-shells/fish`.
