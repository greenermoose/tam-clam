# The best ideas, by topic

This file gathers the ideas from every program in this folder — 127
shells, libraries, tools and ancestors from the survey in
`linux-shell-programs-2026-12-19.csv` — grouped by what they are for,
with where each one came from. Start here; follow the per-program files
for reasons and source locations. Each file's *Source basis* line says
how well it was checked: seven shells (bash, dash, zsh, fish, mksh,
oils, busybox ash) were read from source on 2026-11-17, others were
checked against their primary repo or docs on 2026-12-19, and the rest
are starter notes from the survey to check before acting.

Phase marks were updated on 2026-12-19: PH01–PH04 are done (see
`ROADMAP.md`), PH05 (dogfooding, 0.4.x) is current, and PH06 (fit to be
`/bin/sh`, 1.0.0) is planned. "done" below means the idea has landed.

## 1. Never run the wrong thing

These come first, because a shell that runs the wrong command can destroy
data.

- **Refuse, never approximate.** A feature not built yet is a clear
  error, not a guess. tam-clam's own rule, P1 0.0.1 onward: 0.0.1 refuses
  `$x`, pipes, redirections, globs and reserved words.
- **Parse once.** Command substitutions become a subtree when the script
  is parsed, never text that is parsed again later. Learned from bash's
  double parse (`bash.md`). P2 0.1.0, done.
- **Words as lists of parts,** not text with control bytes inside. The
  in-band bytes of dash and bash (`CTLESC`, `CTLVAR`) have caused bugs for
  decades (`dash.md`). P1 0.0.3, done.
- **Nothing executable from the environment.** No function import
  (Shellshock, `bash.md`), no `ENV` file outside interactive shells,
  prompts not re-parsed as code. From the start.
- **POSIX exactly, in POSIX mode,** targeting POSIX.1-2024 (Fred's
  decision, 2026-11-17). Where POSIX leaves a choice, follow
  dash and bash --posix when they agree, and write down the choice when
  they do not (`oils.md`, known differences). P2, done.
- **Read standard input a byte at a time,** so a command reads the lines
  after it, as POSIX requires (dash, bash). P1 0.0.1, done.
- **A strict reference shell as an oracle.** posh is pdksh stripped down
  to expose non-portable `/bin/sh` scripts (`posh.md`). Our `--lint`
  mode (P2 0.1.5, done) is the shipped form of that idea; posh in the
  spec suite would show us what to warn about next. consider, PH06.
- **Write the policy rules down.** FreeBSD sh carries concrete rules —
  profile directories, scripts with no shebang — as decisions, not
  accidents (`freebsd-sh.md`). adopt for PH06: every `/bin/sh` edge
  (no-shebang scripts, `ENV` handling) gets a written rule.
- **One binary, named personalities.** cjsh ships `--posix`, `--minimal`
  and `--secure` modes in one program (`cjsh.md`); loksh opens with
  restricted shell modes for locked-down use (`loksh.md`); bosh builds
  obosh/pbosh/bosh personalities from one codebase (`bosh.md`).
  consider for PH06: a restricted mode is a small, auditable subset,
  not a second shell.
- **Directory files are trusted explicitly, never silently.** direnv
  loads per-directory `.envrc` files only after an explicit allow
  (`direnv.md`); mise activates per-directory environments automatically
  (`mise.md`). reject auto-activation in scripts; if tam-clam ever loads
  per-directory configuration interactively, it follows direnv's
  allow-and-show model, never mise's silent one. consider, PH05.

## 2. Errors that cannot be missed

- **Strict modes with Oils' names:** `strict_errexit` (errexit never
  silently disabled), `command_sub_errexit`, `strict_argv`,
  `strict_arith`, `strict_tilde`, `simple_word_eval`, plus `nounset` and
  `pipefail`; one switch turns on all of them (`oils.md`). P4 0.3.3, done.
- **No rescanning of values** in strict mode: `$x` is one word, never
  split or globbed. The rule of rc (`rc.md`) and of zsh's default
  (`zsh.md`), opt-in for us. P4 0.3.3, done.
- **`pipefail` and `PIPESTATUS`** (bash, fish). P2 0.1.3, P4, done.
- **Messages with file, line and column, and a caret** under the problem
  (fish, Oils, nushell). Line numbers from P1 0.0.1; columns and carets
  in P2, done.
- **An error catalog:** every message documented with an example and a
  test (`oils.md`). P2, done in part; keep adding entries with tests.
- **The last error kept** for inspection (`powershell.md`). consider, PH05.
- **`set -x` that says where** each traced line came from, optionally on
  its own descriptor (`BASH_XTRACEFD`, `bash.md`). P2 0.1.3, done.
- **Diagnostics a linter can act on.** ShellCheck pairs its AST with
  control-flow analysis and ready-made fixes (`shellcheck.md`); mvdan/sh
  reports through one parser for shell and formatter (`mvdan-sh.md`).
  Use both as oracles for what `tam-clam --lint` should warn about.
  adopt as PH06 references, not dependencies.
- **Live diagnostics while typing.** cjsh diagnoses the line as it is
  written (`cjsh.md`); our highlighter already parses for real (P3,
  done), so surfacing its errors in the editor is a PH05 polish item.
  consider.

## 3. Robust by construction

- **Per-command arena memory** with a cap (dash's stack, mksh's `ATEMP`).
  P1 0.0.1, done.
- **Return results; no `setjmp` and `longjmp`** (against bash and dash).
  P1 0.0.1, done.
- **Signal handlers only set flags;** work happens at safe points (dash's
  INTOFF and INTON rule). P1 0.0.1, done.
- **Limits on everything input controls:** word length, words per
  command, nesting depth, recursion depth, here-document size. P1, done.
- **No recursion over lists;** a 65,536-command line runs in a loop. P1
  0.0.1, done.
- **The shell's own descriptors above 10 and close-on-exec.** P1 0.0.1,
  done.
- **Linear-time pattern matching and regular expressions,** our own code,
  so no input can make the shell hang. P2 0.1.0, P4 0.3.1, done.
- **One plain C table for options** (`mksh.md`) and for builtins. P2, done.
- **Self-contained build.** oksh builds from plain C99 with a minimal
  configure step and changes nothing upstream (`oksh.md`). adopt as the
  PH06 build standard: `make` only, no probing build script (against
  mksh's `Build.sh`).
- **Smallness measured against the smallest.** BusyBox hush is the
  lower-bound Bourne shell for MMU-less systems (`busybox-hush.md`);
  Toybox's shell is deliberately incomplete (`toybox-sh.md`). PH06
  start-up and size are measured against dash (done target) with hush
  as the floor we never need to reach.

## 4. Tested against everyone

- **Script tests compared with a reference shell** on every run. P1
  0.0.1, done (`tests/run-scripts.sh`, dash or bash --posix).
- **A spec suite run against several shells,** recording where they
  differ (Oils' `spec/`, `oils.md`; zsh's `Test/`, `zsh.md`). P2 0.1.4, done.
- **Every fixed bug adds a test** (mksh's `check.t`, `mksh.md`). Always.
- **Sanitizer builds** (`make sanitize`). P1 0.0.1, done.
- **Fuzzing** the lexer, parser and expander. P2 0.1.4, done.
- **Interactive tests over a pseudo-terminal,** written in C (fish's
  `tests/pexpects/`, `fish.md`). P3, done.
- **A compatibility oracle in another implementation.** brush tests
  itself against bash as an oracle (`brush.md`); posh exposes
  non-portable scripts by being stricter than POSIX (`posh.md`).
  adopt both roles for the PH06 spec suite: bash --posix and dash
  already, posh when installed.
- **Round-trip tests for parser output.** libdash round-trips its JSON
  AST (`libdash.md`); mvdan/sh tests parser, formatter and interpreter
  against each other (`mvdan-sh.md`). adopt the shape if PH06 grows an
  AST service (see §11): print, reparse, compare.

## 5. Pleasant to type in

- **Syntax highlighting as you type, from the real parser** (fish). P3
  0.2.4, done.
- **Suggestions from history,** accepted with Right, only when they would
  still work (fish; yash's prediction). P3 0.2.4, done.
- **Up and Down search by what is typed** (fish, zsh). P3 0.2.1, done.
- **Abbreviations** that expand in place, so history keeps the real
  command (fish). P4 0.3.4, done.
- **Our own key bindings, ergonomic and mnemonic,** not readline's and
  with no vi mode (Fred's decision, 2026-11-17); **named editor
  actions** users can rebind (zsh's widgets). P3 0.2.0, done.
- **A right prompt** and **`precmd` and `preexec` hooks** (zsh), with
  bash's `PROMPT_COMMAND` and `PS0`. P3 0.2.5, done.
- **Good defaults with no configuration file** (fish). P3, done.
- **A directory jump list** (elvish's location mode; zsh's `cd -<TAB>`).
  Strengthened by zoxide and autojump: rank by frequency and recency,
  accept several search terms, and prune paths that no longer exist
  (`zoxide.md`, `autojump.md`). consider, PH05.
- **History substitution `!!` and `!$`,** interactive only (tcsh, bash).
  P3 0.2.1, done.
- **Spelling correction** (zsh, tcsh). consider, PH05. thefuck shows
  the interactive form: propose fixing the *previous* command, always
  with explicit confirmation (`thefuck.md`). consider for PH05, under
  a plainer name.
- **Context-aware history ranking.** McFly ranks matches by working
  directory, frequency and exit status (`mcfly.md`). consider an
  explainable version for PH05: the same signals, no neural network.
- **Cheat sheets with blanks to fill.** navi prompts for a snippet's
  arguments, previews it, then runs it (`navi.md`); tldr-pages is the
  same idea as a static corpus (`tldr-pages.md`). consider, PH05: a
  snippet mode fits the Tam Guide better than it fits the shell core.
- **Prompt segments with budgets.** Starship builds the prompt from
  modules (directory, git, versions) with timeouts and caching
  (`starship.md`); Powerlevel10k adds an instant prompt and a transient
  prompt that shrinks after you press Enter (`powerlevel10k.md`).
  consider for PH05, inside our own prompt escapes — no daemon, no
  mandatory icon font.

## 6. History that is never lost

- **Shared between open shells,** with timestamps, durations, exit
  status and directory (zsh's extended history, fish's records). P3
  0.2.1, done.
- **Single `O_APPEND` writes** of whole records, so concurrent shells
  never interleave and no lock file is needed (our design, against zsh's
  lock file). P3 0.2.1, done.
- **A reader that skips a damaged record** instead of failing. P3.
- **A private mode** with no history (fish). P3 0.2.1, done.
- **History as context data.** Atuin records host, session and working
  directory beside each command, filters secrets out, and searches by
  all of them (`atuin.md`). consider for PH05: host and session fields
  and secret filtering fit our append-only file; its cloud sync does
  not (see §10). Scripts that read a private history file must stay
  possible: McFly keeps a plain history file beside its database
  (`mcfly.md`) — a lesson in not locking the user out of their own
  record.

## 7. Completion

- **One small declarative file per command,** loaded only when needed
  (fish's `share/completions/`). P3 0.2.3, done (our `.comp` files).
- **Completion files generated from man pages** (fish's
  `create_manpage_completions.py`). P4 0.3.4, done
  (`tools/tam-clam-gen-comp`).
- **Enough of bash's `complete -F`** to reuse bash-completion scripts.
  consider, PH06.
- **Not zsh's `zstyle` system:** powerful but too hard to understand
  (`zsh.md`).
- **One spec, rendered for many shells.** carapace writes each
  completion once — flags, subcommands, callbacks — and renders it for
  every shell it supports (`carapace.md`). adopt the model: our `.comp`
  files are already the local instance; keep them small, inspectable
  text. A bounded callback (run this command for candidates) is the
  one dynamic escape hatch worth considering, synchronous only.
- **Descriptions beside candidates.** Inshellisense shows what each
  completion *means*, from IDE-style specs (`inshellisense.md`).
  consider description-carrying `.comp` entries for PH05; reject its
  Node runtime, its PTY wrapper and stale-spec problem.
- **One picker for every list.** fzf's shell integration offers the
  same fuzzy picker for history, files and directories (`fzf.md`).
  consider for PH05: if tam-clam grows a picker (history search,
  jump list, snippet mode), it is one widget with several sources,
  not a feature per source.

## 8. The extras, without breaking POSIX

- **bash's spellings** for arrays, associative arrays, `[[ ]]`, `local`,
  `declare`, brace expansion, process substitution, `+=` (bash; ksh93 and
  mksh show they fit a small shell). P4, done.
- **`$'...'` and `pipefail`,** which POSIX.1-2024 adopted. P2, done.
- **`**` recursive globbing** (zsh, bash's `globstar`); glob qualifiers
  are a consideration (zsh). P4 0.3.2, done for `**`.
- **No-fork command substitution** `${ cmd; }` and `${| cmd; }` (ksh93,
  bash 5.3, zsh). consider, PH06.
- **`printf %q` and `${var@Q}`** for safe quoting (bash). P2, done.
- **Run-time options, never build-time ones** (against busybox's
  `ENABLE_ASH_BASH_COMPAT`). Always. BusyBox hush makes the same
  features compile-time switches (`busybox-hush.md`) — right for an
  embedded multicall binary, wrong for a system `/bin/sh`.
- **zsh-style emulation scoped to a function** (`emulate -L`), as the
  model for turning strict modes on locally. P4, done.
- **Catching errors as control flow.** es has `throw`/`catch`
  (`es.md`), elvish makes a failed command an exception unless handled
  (`elvish.md`), Murex has `try`/`catch` (`murex.md`). consider one
  spelling for PH06, probed against POSIX traps first; our strict
  modes (done) already cover the safety goal.
- **Typed authoring that ships plain shell.** Amber and cotowali are
  not shells: they compile a typed language down to auditable POSIX sh
  with no runtime (`amber.md`, `cotowali.md`). consider as future
  authoring tools *outside* tam-clam for installer scripts; the shell
  itself stays untyped.
- **A `getopts` that documents itself.** ksh93 gets `--help` and a man
  page from the one usage string (`ksh93.md`). consider, PH05, in
  POSIX mode only where it cannot change script meaning.

## 9. Small, fast and frugal

- **Start-up as fast as dash's** (`dash.md`). Measured in P6.
- **`vfork` or `posix_spawn`** for simple commands (dash, busybox, fish).
  consider, PH06 — PH02 shipped without it; measure first.
- **Builtins avoid forks;** PATH lookups are cached (`hash`). P2, done.
- **No threads, no timers, no polling** while waiting for input; cached,
  bounded checks for highlighting (against fish's background threads).
  P3, done.
- **A line editor in a few thousand lines** (busybox's `lineedit.c`). P3,
  done.
- **No dynamic modules** (against zsh's `zmodload`). Always.
- **Plain C99, one obvious build.** oksh's minimal configure and
  upstream-first changes (`oksh.md`), and loksh's Linux-only trimming
  (`loksh.md`), bracket the PH06 choices: build simply, and let
  Tamlinux-only targeting remove portability shims rather than add
  features.

## 10. Rejected, and why

- **A new, non-POSIX language** (fish, elvish, nushell, rc, es, xonsh,
  YSH, ion, cosh, dune, reshell, oh, murex): Fred chose a POSIX core.
- **Structured data in pipes** (nushell, PowerShell, elvish, murex,
  cosh, reshell, marcel): every external command speaks bytes.
- **Universal variables** (fish): need file watching; energy and
  complexity.
- **Arrays from 1 and no splitting by default** (zsh): break POSIX
  scripts.
- **Large private runtimes** (ksh93's sfio and AST, .NET, Python, Go,
  Rust, the JVM, Node): against "the C library and libtam". This now
  covers most of the scripting-language shells — xonsh, babashka,
  groovysh, zx, ipython, pry, rush, psh, zoidberg, rash, gash, ngs,
  ammonite — whose *spellings* we mine in §8 and §12 while rejecting
  the runtimes.
- **The csh language** (tcsh, csh, hamilton-csh).
- **yacc and generated tables** (bash, dash, rc).
- **Cloud anything in the core:** synced history (atuin's sync,
  `atuin.md`), AI command generation by network service (all of §15),
  telemetry. The shell must work offline and deterministically.
- **Background daemons and watchers:** Powerlevel10k's gitstatus
  daemon (`powerlevel10k.md`), fish's universal-variable notifier,
  inshellisense's PTY wrapper (`inshellisense.md`). Cached, bounded,
  synchronous checks only.
- **Auto-activation from directories** in scripts (direnv's and mise's
  default behaviour, `direnv.md`, `mise.md`); see §1 for the trusted
  interactive form.
- **Shell frameworks as a dependency** (oh-my-zsh, prezto, bash-it,
  ble.sh, powerlevel10k as a shipped component): config sprawl that
  hides where a setting came from (`oh-my-zsh.md`, `prezto.md`,
  `bash-it.md`, `ble-sh.md`). Mine their ideas; ship none of them.
- **Build-time feature switches** for a system shell (busybox,
  hush): see §8.
- **Loading code at run time** (zsh modules, ksh93 loadable builtins,
  xonsh xontribs as a core mechanism): a shell must always start, and
  what it loaded must be auditable from its own files.

## 11. The parser as a library

A repeated pattern in the wider survey: the shell's parser is worth
more separated from the shell than inside it.

- **A C library with a thin shell on top.** mrsh/libmrsh is "POSIX
  compliant, no less, no more" as a library, for highlighters, linters
  and other shells (`mrsh.md`). adopt as the design reference if
  tam-clam's parser ever serves `tam-pane` or `tam-last`: library
  first, binary second.
- **An AST you can print and reparse.** libdash turns dash into a
  linkable library with a JSON AST that round-trips (`libdash.md`);
  mvdan/sh does the same with a formatter (`mvdan-sh.md`). consider
  for PH06, but only in our own lossless tree: JSON is a wire format
  for tests, not the tree's home.
- **Error-tolerant, incremental syntax.** tree-sitter-bash keeps
  parsing through errors and heredocs, so an editor can highlight a
  half-typed command (`tree-sitter-bash.md`). consider for tam-last's
  sake; reject the JavaScript grammar runtime. Our editor avoids the
  problem by parsing with the real parser on complete-enough lines.
- **A parser that executes nothing.** bashlex exists only to walk
  bash syntax (`bashlex.md`). The lesson is the split itself; its
  GPL terms and Python runtime keep it a reference, never a component.
- **Linting as dataflow, not grep.** ShellCheck's parser feeds a
  control-flow analysis that finds real bugs and proposes fixes
  (`shellcheck.md`). adopt as the PH06 oracle for `--lint` coverage:
  every ShellCheck rule class is a candidate warning until measured
  noise says otherwise.

## 12. A Lua face, someday

Tamlinux scripts in Lua 5.5, so the Lua-embedding shells are the
closest relatives this survey found. Everything here is future and
post-PH06, gated on never changing POSIX script semantics.

- **Lua-first with a shell fallback.** Hilbish is configured and
  scripted in Lua, falling back to sh only when Lua has no answer
  (`hilbish.md`). consider the inverse arrangement for us: POSIX
  semantics always, Lua only where the user asks for it.
- **Two syntaxes, one keystroke apart.** schemesh switches between
  shell and Scheme with `(` (`schemesh.md`). consider the switching
  UX for a future Lua mode; reject structured pipelines.
- **Lua globals become commands.** wisp needs no binding boilerplate:
  a global in its init file is a command (`wisp.md`). consider for
  interactive use only; command lookup in scripts stays POSIX.
- **A REPL that feels finished.** lua-repl contributes autoreturn,
  pretty-printed tables and `_` for the last value (`lua-repl.md`);
  luash shows how small a metatable command kernel can be, and where
  it breaks — parallel pipelines (`luash.md`). adopt autoreturn and
  pretty tables if a Lua face is ever built; recheck both against
  Lua 5.5 first, as both predate it.
- **Shell notation expanding into the host language.** scsh embeds
  shell process notation in Scheme (`scsh.md`); tclsh is the
  historical parallel, an embeddable command language whose uniform
  substitution rules are the cautionary tale (`tclsh.md`). The
  relative worth keeping: process objects and one substitution rule,
  stated plainly.
- **Privacy as a default.** janetsh ships with no history by default
  (`janetsh.md`). If tam-clam ever grows modes, the private one
  (done for history, §6) is the model: off means off.

## 13. Rescue and embedded consoles

tam-clam's goal is `/bin/sh` on a full Linux system (PH06), which
makes the rescue shells a fitness test rather than a target.

- **A shell that runs when everything else is broken.** sash is a
  static rescue shell with `-cp`, `-tar` and `-mount` built into the
  shell itself (`sash.md`); Toybox boots to a shell with mkroot
  (`toybox-sh.md`). consider for PH06: measure tam-clam against sash's
  question — what still works with a broken rootfs and no libc extras?
- **Do not break the rescue path that exists.** mkinitcpio's `/init`
  runs ash and drops to an emergency shell as PID 1 fallback
  (`mkinitcpio-emergency-shell.md`). adopt as a PH06 constraint in
  writing: scripts in the initramfs must keep working.
- **Diagnostics as a bundle.** dracut writes `rdsosreport.txt` — the
  state of the boot problem in one file (`dracut-emergency-shell.md`).
  consider the shape for tam-clam's own bug reports: one file, no
  journal archaeology.
- **Export a C function, get a command.** letter-shell registers
  commands from C symbols at link time (`letter-shell.md`); Zephyr and
  NuttX build multi-instance command trees over serial transports
  (`zephyr.md`, `nuttx.md`). consider for a future tam-* debug console,
  not for the core shell; RTOS transports are out of scope.
- **Separate the editor from execution.** microrl/microsh keeps line
  editing behind callbacks (`microrl-microsh.md`) — the same split
  libtam already gives us. No action; recorded as prior art.

## 14. Lineage: what the ancestors got right

- **A script file is a command.** RUNCOM, 1963, is where `.rc` files
  and the rc name come from (`runcom.md`). Our `~/.rc` loading (P4,
  done) is this idea, knowingly.
- **The shell is replaceable, and values come back.** Multics made the
  shell a user process and let `[...]` return values (`multics.md`) —
  the ancestor of command substitution done right (§1, parse once).
- **Completion plus inline help.** TENEX offered ESC completion and
  `?` help on long command names (`tenex.md`): a command line that
  explains itself. Our `help` builtin (P4 0.3.10, done) and `.comp`
  files are the modern form.
- **A minimal core, helpers outside.** Thompson's shell kept builtins
  few and left `if`, `glob` and `goto` outside (`thompson.md`). The P1
  lesson, learned a second time.
- **The baseline itself.** Bourne's V7 shell is what POSIX sh descends
  from (`bourne.md`); where we break with it, we break knowingly.
- **Every builtin parses the same way.** DCL's verb/qualifier grammar
  and CLI$ parser library influenced PowerShell (`dcl.md`). Our
  builtins parse through libtam's `tam_parse` (P5 0.4.7, done) —
  the same conviction, POSIX operands.
- **A worksheet you can execute.** MPW Shell ran any line of text as
  a command, with output into windows (`mpw.md`). Horizon only: a
  tam-pane worksheet is a compositor idea, not a shell one.
- **The family tree is short.** Almquist's ash (`almquist-ash.md`) is
  the ancestor of dash, busybox ash and FreeBSD sh alike; reading one
  well (dash, done) covers the line.

## 15. AI and natural language: horizon only

Seventeen programs in the survey generate commands with a model
(`aish.md`, `butterfish.md`, `warp.md`, `wave-terminal.md`,
`shellgpt.md`, `ai-shell.md`, `aichat.md`, `copilot-cli.md`,
`amazon-q-kiro.md`, `open-interpreter.md`, `mods.md`, `llm.md`,
`shell-ai.md`, `yai.md`, `zsh-copilot.md`, `shell-genie.md`,
`gsh.md`). None belongs in the core: tam-clam is offline,
deterministic and auditable, and a network call in command lookup
breaks all three. What survives as principle, for a possible PH05
opt-in helper outside the core:

- **Show the command before anything runs.** Butterfish keeps the
  generated command editable and visible, with the history it used
  shown beside it (`butterfish.md`). That transparency is the whole
  idea worth keeping: provenance you can read, a command you can fix.
- **Separate the modes by a prefix you can see.** Butterfish's `!`
  agent and `@` one-command forms, and the `;` shell mode of the
  Julia REPL (`julia-repl.md`), all keep shell syntax and helper
  syntax apart by one typed character. Guessing which language a
  line is in (xonsh, §10) is the failure this avoids.
- **Blocks are a terminal idea, not a shell idea.** Warp and Wave
  group output into blocks with agent panels (`warp.md`,
  `wave-terminal.md`). If that future comes to Tamlinux it arrives
  in tam-pane/tam-last, never in tam-clam's language.
- **Local and inspectable, or nothing.** A helper that cannot say
  what it sent, to whom, and why, is rejected on sight. Most of the
  seventeen cannot say it; their files record the gaps.

## Ideas of our own

- **Refusals name the plan.** "pipelines are not supported yet; see
  ROADMAP.md". Done.
- **A syntax check mode,** `tam-clam -n script`, as POSIX's `set -n`
  allows, with column-precise messages: a lint pass for free. P2 0.1.3,
  done.
- **Lint warnings for legal but risky code** (unquoted `$x` in `[ ]`,
  `cd` without a check in a script) in the same parser that runs the
  code, with each warning at its line and column. Fred said yes on
  2026-11-17. P2 0.1.5, done. PH06 adds ShellCheck's rule classes as
  the checklist (§11).
- **A formatter** built on a lossless syntax tree (fish's `fish_indent`,
  Oils, mvdan/sh's shfmt). consider, PH06: shfmt is the oracle, our
  parser the tree (§11).
- **The Linux console as a first-class terminal:** the editor and
  highlighting work on `TERM=linux` without terminfo. P3, done.
- **An AST service for the desktop.** mrsh, libdash and tree-sitter
  all separate parsing from executing (§11). If tam-last or tam-pane
  need shell syntax, they should get it from tam-clam's parser as a
  library, not a fourth parser. future, post-PH06.
- **A Lua face, gated.** §12: opt-in, interactive-first, invisible to
  POSIX scripts. future, post-PH06, and Fred's word to start it.
- **A one-file diagnostic bundle.** dracut's `rdsosreport.txt` (§13)
  adapted: tam-clam bug reports as one file a maintainer can read
  without the journal. consider, PH05.

