# tam-clam roadmap

`tam-clam` is Tamlinux's POSIX.1-2024 shell with interactive line editing,
written in C17 on top of `libtam`.

- **Current version:** `0.4.15` (branch `dev`)
- **Progress:** 4 of 6 phases done (PH01–PH04 done; PH05 in progress — dogfooding since Tamlinux 0.7.0)
- **Versioning:** Semantic versioning; during 0.x, minor marks a phase and
  patch marks milestones or fixes within it.

## Phase summary

| Phase | Versions | Goal | Plan | Status |
| --- | --- | --- | --- | --- |
| **PH01** | 0.0.x | Foundation: simple commands, pipelines, expansions, compound commands, functions | [P01-foundation.md](plans/P01-foundation.md) | Done |
| **PH02** | 0.1.x | Full POSIX.1-2024 language, builtins, spec tests, fuzzing, and `--lint` mode | [P02-posix-language.md](plans/P02-posix-language.md) | Done |
| **PH03** | 0.2.x | Interactive line editor, history, job control, completion, highlighting, prompts | [P03-interactive.md](plans/P03-interactive.md) | Done (2026-11-24) |
| **PH04** | 0.3.x | Arrays, `[[ ]]`, strict modes, abbreviations, rc/help, and `libtam` integration | [P04-extras.md](plans/P04-extras.md) | Done (2026-11-26) |
| **PH05** | 0.4.x | Dogfooding as Fred's interactive shell with daily-use bug fixes | [P05-dogfood.md](plans/P05-dogfood.md) | In progress (since Tamlinux 0.7.0) |
| **PH06** | 1.0.0 | Fit to serve as `/bin/sh` (system scripts and full spec suite) | [P06-bin-sh.md](plans/P06-bin-sh.md) | Planned |

## Decided

Fred decided these on 2026-11-17:

- The language is a POSIX sh core that runs any POSIX script exactly, plus
  the bash and zsh features people use (arrays, `[[ ]]`, `local`, history,
  completion). Safer modes are opt-in. `tam-clam` can become `/bin/sh` one
  day.
- The only dependencies are the C library and `libtam`.
- `tam-clam` has a lint mode that warns about legal but risky code.
- The language target is POSIX.1-2024.
- The line editor has `tam-clam`'s own ergonomic, mnemonic key bindings
  (no vi mode; readline is not the model).

## Phases and milestones

### Phase PH01: Foundation (0.0.x) — [P01-foundation.md](plans/P01-foundation.md)

| Version | Milestone | Status |
| --- | --- | --- |
| **0.0.1** | Skeleton: simple commands, quoting, `;`/newline lists, comments, PATH search, exit statuses, core builtins, `-c`/script/stdin | Done |
| **0.0.2** | Pipelines, AND/OR lists, `!`, and redirections including here-documents | Done |
| **0.0.3** | Shell variables, environment, parameter expansion, special/positional parameters, tilde expansion, logical `cd` | Done |
| **0.0.4** | Compound commands (`if`, `while`, `until`, `for`, `case`, `{ }`, subshells) and functions | Done |

### Phase PH02: The POSIX language (0.1.x) — [P02-posix-language.md](plans/P02-posix-language.md)

| Version | Milestone | Status |
| --- | --- | --- |
| **0.1.0** | Command substitution, `$'...'` strings, arithmetic expansion, field splitting, and globbing | Done |
| **0.1.1** | Background commands, `wait`, `trap`, and POSIX special builtins | Done |
| **0.1.2** | POSIX regular builtins (`read`, `printf`, `echo`, `test`, `getopts`, `command`, `type`, `umask`, `alias`) | Done |
| **0.1.3** | `set -e`, `set -u`, `set -o pipefail`, and `set -x` with line numbers | Done |
| **0.1.4** | POSIX spec tests (against dash, bash --posix, mksh, ash) and parser/expander fuzzing | Done |
| **0.1.5** | Lint mode (`tam-clam --lint script`) warning on legal but risky shell code | Done |

### Phase PH03: Interactive (0.2.x) — [P03-interactive.md](plans/P03-interactive.md)

| Version | Milestone | Status |
| --- | --- | --- |
| **0.2.0** | Line editor on `libtam` (`tam_tty`, `tam_key`, `tam_uni`): UTF-8, wide chars, bracketed paste | Done |
| **0.2.1** | Append-only shared history with timestamps, prefix search, `Ctrl+F` search, `Alt+L`, `--private` | Done (2026-11-24) |
| **0.2.2** | POSIX job control (`fg`, `bg`, `jobs`, `Ctrl+P`/`Ctrl+\`, process groups, `%n`) | Done (2026-11-24) |
| **0.2.3** | `Tab`/`Shift+Tab` completion for commands, files, variables, users, and `.comp` files | Done (2026-11-24) |
| **0.2.4** | Live syntax highlighting from real parser and dimmed history suggestions | Done (2026-11-24) |
| **0.2.5** | Prompts: `PS1` escapes, right prompt, and `precmd`/`preexec` hooks | Done (2026-11-24) |

### Phase PH04: The extras (0.3.x) — [P04-extras.md](plans/P04-extras.md)

| Version | Milestone | Status |
| --- | --- | --- |
| **0.3.0** | Indexed and associative arrays | Done (2026-11-24) |
| **0.3.1** | `[[ ]]`, linear-time POSIX ERE `=~`, `local`/`declare`, and brace expansion | Done (2026-11-24) |
| **0.3.2** | Process substitution `<(...)`/`>(...)` and `**` recursive globbing | Done (2026-11-24) |
| **0.3.3** | Strict modes (Oils-named strict options and `set -o strict`) | Done (2026-11-24) |
| **0.3.4** | Fish-style abbreviations (`abbr`) and man-page completion generator (`tools/tam-clam-gen-comp`) | Done (2026-11-24) |
| **0.3.5** | Add `-v` as synonym for `--version` | Done (2026-11-24) |
| **0.3.6** | One-handed chord composer, command menu, and deepest-two-level cwd in default `PS1` | Done (2026-11-25) |
| **0.3.7** | Interactive startup configuration loading and guidance | Done (2026-11-26) |
| **0.3.8** | Load interactive run commands from `~/.rc` | Done (2026-11-26) |
| **0.3.9** | Add `help` builtin with usage guide and keybindings | Done (2026-11-26) |
| **0.3.10** | Move line editor onto `libtam`; fix history, pipes, and temp file handling | Done (2026-11-26) |

### Phase PH05: Dogfood (0.4.x) — [P05-dogfood.md](plans/P05-dogfood.md)

| Version | Milestone | Status |
| --- | --- | --- |
| **0.4.0** | Delivered in Tamlinux 0.7.0; Fred uses `tam-clam` as his interactive shell (bash stays login shell), plus Wayland/X11 `Ctrl+V` clipboard paste | Done (2026-11-28) |
| **0.4.1** | Complete remaining POSIX shell options (`-v`/`verbose`, `-b`/`notify`, `-h`/`hashall`, `-o ignoreeof`) | Done (2026-11-28) |
| **0.4.2** | Indirect expansion (`${!x}`) and prefix name listing (`${!prefix*}` / `${!prefix@}`) | Done (2026-11-29) |
| **0.4.3** | `declare -f` / `typeset -f` print reparseable function bodies | Done (2026-11-29) |
| **0.4.4** | Built on libtam 0.20.6: `Ctrl+\` decodes as backslash, and only a lone Esc cancels on the escape timeout | Done, accepted by Fred (2026-11-29) |
| **0.4.5** | Build against `libtam` 0.20.7 | Done (2026-11-30) |
| **0.4.6** | Line editor steps and measures grapheme clusters | Done (2026-11-30) |
| **0.4.7** | Parse builtin operands with `libtam`'s strict `tam_parse` | Done (2026-11-30) |
| **0.4.8** | Keep the shell help within portable C string limits | Done (2026-12-04) |
| **0.4.9** | Offer Welcome, Go and help at the interactive prompt | Developed (2026-12-15); Fred's trial pending |
| **0.4.10** | Tab completion escapes `(`, `)`, `&`, `$` and other shell metacharacters in file names | Developed (2026-12-21); Fred's trial pending |
| **0.4.11** | `make` rebuilds the version-stamped objects when `VERSION` changes | Developed (2026-12-21) |
| **0.4.12** | Tab with several matches inserts only their common part and picks none; the common part never ends mid-escape or mid-character, and over 512 matches insert nothing | Developed (2026-12-21); Fred's trial pending |
| **0.4.13** | Tab completes inside quotes, after `$VAR`, `${VAR}`, `~user` and `=`, and with the cursor mid-word; command names are escaped; Tab after `)` or `>` no longer hangs the shell | Developed (2026-12-21); Fred's trial pending |
| **0.4.14** | Key hints: in tam-last's footer row (tam-last 0.3.21), otherwise a dim line under the input; `TAM_CLAM_HINTS=0` turns them off | Developed (2026-12-21); Fred's trial pending |
| **0.4.15** | Show `tam-clam vX.Y.Z` in the OSC 7777 footer and hint line to match `tam-last`'s header | Done (2026-12-23) |
| **0.4.x** | Daily-use fixes recorded in `bugs/` and PH06 `/bin/sh` readiness checks | Planned |

### Phase PH06: `/bin/sh` (1.0.0) — [P06-bin-sh.md](plans/P06-bin-sh.md)

| Version | Milestone | Status |
| --- | --- | --- |
| **1.0.0** | Fit to serve as `/bin/sh`: runs system scripts and passes full spec suite (adoption only on Fred's word) | Planned |

## Keyboard slices · [P07](plans/P07-prompt-actions.md)

Search shared actions in the Ctrl+E menu and insert text at the prompt,
including on a VT and over SSH. Say "Do the next work slice for tam-clam" to
continue.

| Version | Milestone | Status |
| --- | --- | --- |
| **0.5.0** | Search and insert actions at the prompt (KB15) | Planned |

## How a milestone is done

A milestone is done when its acceptance checks in the phase plan pass and
Fred has tried the build. When a milestone lands, bump `VERSION`, update
the phase plan's status, and update this roadmap in the same change.
