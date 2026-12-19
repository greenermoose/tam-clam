# BusyBox hush

*Source basis: read from local source 2026-12-19 (`~/Code/busybox/shell/hush.c`); licence per CSV.*

## What it is

- **Language:** C; `shell/hush.c` is 13,063 lines in one file in the
  local clone (busybox tree license GPL-2.0-only per the CSV, so ideas
  only, never code — see `UPSTREAM.md`). The file header itself says
  "GPLv2 or later".
- **Scope:** a second, independent Bourne shell inside BusyBox,
  written from scratch (parser by Larry Doolittle, 2000–2001; execution
  engine adapted from lash/ladsh). Aim: smaller and simpler than ash,
  usable without an MMU, for embedded and initramfs scripts. Principal
  developer: BusyBox project; Denys Vlasenko. Active in BusyBox.

## Ideas worth taking

- **The tiny lower bound.** hush is what a Bourne shell costs when
  stripped to grammar, expansions, builtins and redirection: no
  job-control grandeur, no [[ ]] initially, no process substitution.
  It is the floor PH06 startup/size budget should be measured against,
  next to dash. — adopt (done as benchmark stance; PH06 measurement
  owed).
- **Parser-in-control input.** The header's key design note: the parser
  asks for input as needed instead of the reader driving, which makes
  recursion across substitutions and continuation lines natural. Our
  byte-at-a-time `src/input.c` reached the same shape from POSIX.
  — adopt (done, PH01).
- **One `pipe` structure for everything.** Every command list —
  pipelines, `if`, loops, `{ }` groups, subshells — is a list of pipes
  with a `res_word` and a `followup` (`SEQ`/`AND`/`OR`/`BG`). One
  execution shape instead of a tree-walk per construct keeps a small
  shell small. — consider (PH06 audit of `src/exec.c`; do not refactor
  a working shell for elegance alone).
- **Compile-time feature toggles** (`ENABLE_HUSH_*` Kconfig switches):
  here-docs, job control, [[ ]], arithmetic each removable. The cost
  model is right (know what every feature weighs); the mechanism is
  wrong for us, since two builds behaving differently breaks PH06.
  — consider (PH06, as a size audit only).
- **`hush_test/` suite by topic** (`hush-arith`, `hush-heredoc`,
  `hush-psubst`, `hush-quoting`, ... with `run-all`). Topic-splitting
  a shell test suite is the same habit as zsh's `Test/` and mksh's
  `check.t`. — adopt (done, PH02 spec suite habit).
- **Bash-compat TODOs kept in the source header.** hush lists exactly
  which bashisms it lacks ([[ ]], <(...), (( )), `${!var}`) in one
  place. A named gap list is a good model for tam-clam's PH06
  conformance notes. — adopt (PH06 docs).

## Things to avoid

- **One 13,000-line file.** Our modules stay under about 800 lines.
- **Incomplete POSIX corners shipped as "good enough"** (its own TODO
  list names `fc`, `command -p`, here-doc optionality). PH06 must
  either do them or document them as nonconformances, yash-style.
- **Taking code.** GPL-2.0-only tree (`UPSTREAM.md`); ideas only.

## Where to look

- `shell/hush.c` (header design notes and TODO lists), `shell/hush_doc.txt`
  (pipe-structure walkthrough), `shell/hush_test/`, `shell/Config.src`.
- Local clone: `~/Code/busybox`; CSV URL `https://busybox.net/`.
