# zoxide
*Source basis: CSV survey 2026-12-19, checked against primary repo 2026-12-19.*

## What it is

Rust, MIT (CSV: Verified; README reports v0.11.0-era). Not a shell; a tool that wraps or extends a shell — a directory jumper. A shell hook records `cd` visits; `z foo bar` jumps to the highest-ranked matching directory, `zi` picks interactively (via fzf), `z` otherwise behaves like `cd`.

## Ideas worth taking

- **Frecency ranking** (frequency × recency) with decay/pruning of stale paths — **adopt the algorithm as a tam-clam builtin idea (PH05/future)**: synthesis §5 already wants elvish's location-mode jump list; frecency over tam-clam's own visited-dirs list is the concrete form. Matching: multi-term substrings, trailing `/` for subdir.
- **Prune entries whose path no longer exists, on use** — keeps the list honest without a watcher. **adopt (same)**; check existence lazily like fish's suggestion validation.
- **`z -` for previous directory** — already POSIX `cd -`/`OLDPWD` territory. **done/consider**: ensure it stays obvious in `help` (PH05).
- **Interactive pick (`zi`)** — **consider (future)** only via tam-clam's own picker/menu (PH04 command menu), never an external fzf dependency.

## Things to avoid

- **Replacing `cd` globally / shadowing a POSIX builtin** — silently changes script semantics; PH06 `/bin/sh` fit forbids it. reject: an explicit `jump`-style name, `cd` untouched.
- **Rust binary + per-`cd` hook process** — fork per directory change, extra dep. reject as component; implement ranking in C if at all.
- **Background scoring daemon** — none needed and none allowed. reject.

## Where to look

- https://github.com/ajeetdsouza/zoxide — README matching algorithm, `src/db/`, shell init templates in `contrib/`.
