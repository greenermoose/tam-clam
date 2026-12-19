# dash

*Source basis: read from source 2026-11-17 (commit in UPSTREAM.md); refreshed against CSV survey 2026-12-19.*

## What it is

- **Language:** C, about 16,800 lines. **License:** BSD (from the
  4.4BSD ash), with a few GPL files; the CSV licence is "BSD (partial
  clause)".
- **Scope:** the Debian Almquist shell, a small, fast POSIX shell. It is
  `/bin/sh` on Debian and Ubuntu, and the reference shell our script
  tests prefer when it is installed. Principal developer: Herbert Xu.
  Active.
- `src/TOUR` is the original 1989 design paper by Kenneth Almquist; still
  the best short introduction to how a shell is put together.

## Ideas worth taking

- **A recursive-descent parser** over the POSIX grammar (`parser.c`).
  Proves the POSIX grammar needs no yacc table. — adopt (done, PH01
  0.0.1; ours is written fresh).
- **A stack allocator for per-command memory** (`memalloc.c`, `stalloc`
  and `STPUTC`). Everything a command allocates is freed by resetting one
  pointer, so leaks cannot accumulate across commands. — adopt (done,
  PH01 0.0.1 as `tc_arena`, without the `longjmp`).
- **Here-documents kept in memory** rather than temporary files. The TOUR
  explains why: temporary files were a source of bugs. — adopt (done,
  PH01 0.0.2, with a size cap).
- **Here-documents read after the newline,** from a list of pending
  documents (`heredoclist`, `parseheredoc`). — adopt (done, PH01 0.0.2).
- **INTOFF and INTON:** critical sections in which an interrupt is held
  until the section ends. Signals acting only at safe points is what
  keeps job control correct. — adopt (done, PH01/PH02 as a rule;
  macros not taken).
- **`vfork` for simple commands** (`jobs.c`, `vforkexec`). It skips
  copying page tables, so starting commands costs less time and energy;
  the child must touch nothing but `execve`. Still not used in
  `src/exec.c`. — consider (PH06, needs a careful audit).
- **PATH search in the child, trying `execve` on each candidate**
  (`exec.c`, `shellexec`). No race between checking and running. —
  adopt (done, PH01 0.0.1).
- **Smallness as a feature.** dash starts fast and is easy to audit.
  It is the standing benchmark for PH06: tam-clam must not lose
  `/bin/sh` fitness by being slow to start. — adopt (done as target,
  PH06 measurement still owed).
- **Reading stdin one byte at a time** (`input.c`) so the shell does not
  swallow lines a command should read. POSIX requires it and system
  scripts rely on it. — adopt (done, PH01; see `UPSTREAM.md`).

## Things to avoid

- **Control bytes in words** (`CTLESC`, `CTLVAR`, `CTLBACKQ` in
  `parser.h`). Bytes 0x81 to 0x88 in input need escaping everywhere, and
  bugs in that escaping have been found for decades. Words as lists of
  parts instead (done, 0.0.3).
- **Generated code** (`mksyntax`, `mknodes`, `mkinit`, `mkbuiltins`). The
  TOUR itself says "there are undoubtedly too many of these". Plain C
  tables are enough.
- **`setjmp` exceptions** (`error.c`). We return results.
- **No interactive comforts.** dash's line editing needs libedit and is
  minimal. Ours is built in (done, PH03).

## Where to look

- `src/TOUR`, `src/parser.c`, `src/expand.c`, `src/eval.c`,
  `src/exec.c`, `src/jobs.c`, `src/memalloc.c`, `src/input.c`.
- Repo: `https://git.kernel.org/pub/scm/utils/dash/dash.git` (CSV).
  Read from source 2026-11-17 at the commit recorded in `UPSTREAM.md`;
  clone path there is `~/Code/dash`.
