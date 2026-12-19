# Oils (OSH and YSH)

*Source basis: read from source 2026-11-17 (`UPSTREAM.md`: `~/Code/oils`
commit `d114978`; clone also at `~/Code/cf-shells/oils`). CSV survey
2026-12-19 agrees on substance; its "Apache-2.0 (partial)" licence
flag is unresolved at CSV level — check file headers before taking
code (UPSTREAM.md records Apache-2.0 as combinable).*

## What it is

- **Language:** Python subset translated to C++ by its own `mycpp`
  for the release build. **License:** Apache-2.0 (see source-basis note).
- **Scope:** Linux/Unix/BSD/macOS; active pre-1.0 (CSV: 0.38.0 in
  sources). Two shells, one runtime: OSH aims to run bash/POSIX scripts;
  YSH is the typed successor (command blocks, Hay DSLs, J8/JSON8/TSV8
  notations per CSV). Its documentation of how shells really behave
  is unmatched.

## Ideas worth taking

- **Spec tests against every shell** (`spec/*.test.sh`, 229 files
  per source read): script + expected output, with `BUG`/`OK`/`N-I`
  markers where shells differ (`## compare_shells: dash bash mksh zsh
  ash`). adopt (done, PH02 0.1.4).
- **Strict options** (`frontend/option_def.py`), each fixing
  one trap without changing valid programs: `strict_errexit`,
  `command_sub_errexit`, `strict_argv`, `strict_arith`,
  `strict_arg_parse`, `strict_tilde`, `simple_word_eval`,
  `sigpipe_status_ok`. adopt (done, PH04 0.3.3) with Oils' names,
  so users can read Oils' docs for ours.
- **Error-handling analysis** (`doc/error-handling.md`): why `$?`,
  `if` and errexit interact badly. adopt (done as reference, PH02/PH04).
- **Error catalog** (`doc/error-catalog.md`): every message with a
  triggering example. adopt (done, PH02): each tam-clam message gets
  an entry and a test.
- **"Known differences" written down**
  (`doc/known-differences.md`). adopt (done): our `arch/` holds the
  same for tam-clam.
- **Errors with exact locations** (line+column, underlined). adopt
  (done, PH02).
- **Lossless syntax tree** (comments/spacing kept) enabling
  formatters. consider (future): needs parser guarantees we have not
  built; pairs with fish's `fish_indent` (`fish.md`).
- **Compatibility upgrade path OSH→typed successor, small native
  binary** (CSV). reject the two-language model for tam-clam (below);
  keep the single-language + strict-modes path (done, PH04).

## Things to avoid

- **A second language (YSH).** reject: Fred chose a POSIX core with
  opt-in strict modes, not two languages. J8/JSON8/TSV8 notations
  likewise stay out of core pipes.
- **Python codebase translated to C++** (`mycpp`, vendored Python
  2.7). reject: far from "C library and libtam only"; also no Python
  in Tamlinux repos.

## Where to look

- CSV repo: https://github.com/oils-for-unix/oils — `spec/`
  (start `spec/errexit*.test.sh`, `spec/word-split.test.sh`,
  `spec/builtin-cd.test.sh`), `frontend/option_def.py`,
  `doc/error-handling.md`, `doc/error-catalog.md`,
  `doc/known-differences.md`, `doc/warts.md`, `osh/word_parse.py`,
  `osh/cmd_parse.py`.
- Local clones read 2026-11-17: `~/Code/oils` (commit `d114978` per
  `UPSTREAM.md`), `~/Code/cf-shells/oils`.
