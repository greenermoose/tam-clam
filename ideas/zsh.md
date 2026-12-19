# zsh

*Source basis: read from source 2026-11-17 (commit in UPSTREAM.md); refreshed against CSV survey 2026-12-19.*

## What it is

- **Language:** C. **License:** zsh's own MIT-style (Berkeley-style)
  licence, with some shipped shell functions under the GPL. The CSV
  marks the licence "partial"; check the file header before taking any
  code (see `UPSTREAM.md`).
- **Scope:** the Z shell, the most feature-rich interactive shell.
  Default on macOS. Its line editor is ZLE (`Src/Zle/`), and its
  completion system lives in shell functions under `Completion/`.
  Principal developers: Paul Falstad (original); zsh-workers / Peter
  Stephenson. Active.

## Ideas worth taking

- **`emulate sh`, `emulate ksh`.** One shell that changes its rules for
  compatibility, and `emulate -L` to do it for one function only. The
  scoped form is the model for our strict modes. — adopt (done, PH04
  0.3.3 strict modes; `local -` scoping from PH02).
- **Glob qualifiers** (`*(.)` regular files, `*(/)` directories,
  `*(om[1,3])` the three newest) and **`**/` recursive globbing**
  (`Src/glob.c`). Recursive glob shipped; qualifiers are the missing
  half and the commonest zsh scripting idiom after it. — adopt (done,
  `**` PH04 0.3.2); consider (qualifiers, PH06).
- **A right prompt** (`RPROMPT`, `Src/Zle/zle_refresh.c`). Status and
  clock live there without costing prompt width. — adopt (done, PH03
  0.2.5).
- **`precmd` and `preexec` hooks.** Run code before each prompt and
  before each command. — adopt (done, PH03 0.2.5).
- **Shared history** (`SHARE_HISTORY`, `INC_APPEND_HISTORY`, extended
  history with timestamps and durations, `Src/hist.c`). Commands from
  every open shell are available in every other. — adopt (done, PH03
  0.2.1, with single `O_APPEND` writes instead of zsh's lock file).
- **Spelling correction** (`CORRECT`: "correct 'gti' to 'git'?").
  Cheap to offer interactively, annoying in scripts; must stay
  interactive-only. — consider (PH05).
- **`auto_cd`, `auto_pushd`, `cd -<TAB>` through the directory stack.**
  Directory navigation is daily interactive work. — consider (PH05).
- **ZLE widgets:** every editor action is a named function, and users can
  bind keys to their own shell functions. Naming actions from the start
  is what lets our own mnemonic keys stay programmable. — adopt (done,
  PH03 0.2.0).
- **Asking the terminal what it supports** (`Src/Zle/termquery.c`,
  2025), instead of trusting terminfo. — adopt (done, PH03; it matches
  libtam's no-terminfo design).
- **`${| ... }` and `${ ... }` no-fork substitution** (`Test/D10nofork.ztst`).
  Same saving as bash 5.3's identical syntax; adopt once if either is.
  — consider (PH06).
- **Loadable builtin modules** (`zmodload`, `Src/Modules/`): the shell
  grows without recompiling. The idea is sound for Tamlinux's
  `tam-*`/`fred-*` split, but a shell that must always start cannot
  depend on a loadable part being present. — reject (PH06 fitness:
  core builtins stay compiled in).
- **A test suite by topic** (`Test/A01grammar.ztst` ...) with a small
  format for input and expected output. — adopt (done, PH02 spec suite).

## Things to avoid

- **Arrays that start at 1** and **no word splitting of `$var` by
  default.** Both break POSIX and bash scripts; zsh only behaves in
  `emulate sh`. Our default is POSIX; no splitting is an opt-in strict
  mode (done, PH04 0.3.3 `simple_word_eval`).
- **Parameter expansion flags** (`${(f)var}`, `${(s.:.)PATH}`) and other
  dense syntax nobody can read later.
- **The completion system's size and configuration by `zstyle`.**
  Powerful but famously hard to understand. Ours is declarative and small
  (done, PH03 0.2.3).
- **`zcompile` wordcode files.** A cache of parsed code adds a second
  format to keep correct; parsing is fast enough.

## Where to look

- `Src/hist.c`, `Src/glob.c`, `Src/Zle/zle_main.c`,
  `Src/Zle/zle_refresh.c`, `Src/Zle/termquery.c`, `Src/builtin.c`
  (`bin_emulate`), `Test/`.
- Local clone read 2026-11-17: `~/Code/cf-shells/zsh` (see `UPSTREAM.md`
  for the recorded commit; CSV URL `https://sourceforge.net/projects/zsh/`).
