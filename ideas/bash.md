# bash

*Source basis: read from source 2026-11-17 (commit in UPSTREAM.md); refreshed against CSV survey 2026-12-19.*

## What it is

- **Language:** C, about 83,000 lines with readline. **License:** GPL v3
  or later (`GPL-3.0` in the CSV).
- **Scope:** the GNU shell, the de facto standard interactive shell on
  Linux, and `/bin/sh` on Arch. `bash --posix` is one of our two
  reference shells. Principal developer: Brian Fox (original); Chet
  Ramey (maintainer). Active; 5.3 in our reference sources.
- The full evaluation is `arch/bash-evaluation.md`.

## Ideas worth taking

- **Its messages and statuses.** "line N: name: command not found", 126
  and 127. Scripts and PH06 spec tests depend on these exact shapes. —
  adopt (done, PH01 0.0.1).
- **The extras people use:** arrays and associative arrays, `[[ ]]`,
  `local`, process substitution, brace expansion, `+=`. Most scripts
  Fred runs expect them, and they fit a POSIX core as opt-in syntax. —
  adopt (done, PH04 0.3.0–0.3.2).
- **`pipefail` and `$'...'`**, both now in POSIX. `pipefail` stops a
  pipeline hiding a failing middle command, which PH06 `/bin/sh` fitness
  needs as an opt-in, never a default. — adopt (done, PH02 0.1.3).
- **`set -x` that says where:** `PS4` with `$LINENO`, `BASH_XTRACEFD` to
  send the trace elsewhere. Tracing to a separate fd is what makes
  debugging a script whose stdout is the payload usable. — adopt
  (done, PH02 0.1.3, `$LINENO` part; separate trace fd PH06).
- **`inherit_errexit`, `lastpipe`, `nullglob`, `failglob`.** Options that
  fix real problems: errexit lost in `$(...)`, useless subshells, and
  unmatched globs passed literally. None is in `src/` yet. —
  consider (PH06).
- **`${ command; }` and `${| command; }`** (bash 5.3): command
  substitution without a fork. Saves a process per substitution, which
  matters for startup cost and no-MMU-style thrift. — consider (PH06).
- **`printf %q` and `${var@Q}`:** quote a value so it can be read back as
  shell input. It makes safe code generation easy, a Tamlinux-wide need.
  — adopt (done, PH02 `printf`).
- **`$EPOCHSECONDS`, `$EPOCHREALTIME`, `$SRANDOM`.** Cheap, useful
  variables; scripts increasingly probe for them. Not built yet. —
  consider (PH05).
- **Coprocesses** (`coproc`): a named two-way pipe to a long-running
  command. Useful for interactive tools, but it needs fd bookkeeping
  well beyond POSIX. — consider (future).
- **Programmable completion (`complete`/`compgen`)** so bash-completion
  scripts work. Our own `.comp` completion shipped in PH03; this large
  API is the compatibility price for thousands of existing completions.
  — consider (PH05).
- **`PROMPT_COMMAND`** and **`PS0`** (printed before a command runs).
  Hooks people already configure in bash startup files. — adopt (done,
  hooks PH03 0.2.5; `PS0` PH05).
- **`--posix` mode as the compatibility contract.** One binary, strict
  POSIX personality for scripts, extensions only outside it. That split
  is the model for PH06: `/bin/sh` behaviour must never depend on
  interactive extras. — adopt (done, PH02 spec suite against
  `bash --posix`).
- **readline's keys** (emacs mode defaults, `~/.inputrc` names). reject
  as the model: Fred decided on 2026-11-17 that tam-clam has its own,
  more ergonomic and mnemonic set. readline's names for actions are
  still a useful checklist of what an editor needs.

## Things to avoid

- **The yacc grammar** and its 28 lexer state flags. Hand-written
  recursive descent instead.
- **Parsing command substitutions twice.**
- **Control bytes in words** (`CTLESC`, `CTLNUL`).
- **Function import from the environment** (Shellshock, 2014).
- **`longjmp` error handling and pervasive global state.**
- **`echo` with options and escapes that depend on `xpg_echo`.** Our
  `echo` follows POSIX and dash; `printf` is the portable answer.
- **Silent errexit suppression** inside functions called from `if`, `&&`
  and `||`. POSIX requires it, so it stays in POSIX mode, but the strict
  mode makes it an error (see `oils.md`).

## Where to look

- `eval.c` (`reader_loop`), `parse.y` (`read_token`, `parse_comsub`),
  `subst.c` (`expand_word_internal`, `param_expand`, `word_split`),
  `execute_cmd.c` (`execute_simple_command`, `shell_execve`), `jobs.c`
  (`make_child`, `wait_for`), `variables.c`, `builtins/*.def`.
- `POSIX` in the source tree lists what `--posix` changes.
- `tests/` has bash's own regression tests (`run-*` scripts with `.right`
  files).
- Local clone read 2026-11-17: `~/Code/cf-shells/bash` (see `UPSTREAM.md`
  for the recorded commit; the CSV URL is
  `https://git.savannah.gnu.org/cgit/bash.git`).
