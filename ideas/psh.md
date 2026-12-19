# psh (Perl Shell)

*Starter notes from CSV survey 2026-12-19. Check against source before acting.*

## What it is

- **Language:** Perl. **License:** GPL+ or Artistic (partial — unresolved).
- **Scope:** shell behaviour (line editing, completion, job control) plus
  Perl control flow in the same session. **Platform:** Unix.
- **Status:** historical (1.8.1, 2007).

## Ideas worth taking

- **A stated hybrid rule:** shell commands run externally, host control flow
  drives them. consider (future) only as a warning: any tam-clam/Lua hybrid
  needs its rule written down in one paragraph, or users cannot predict a line.

## Things to avoid

- **Perl runtime in the shell.** reject; no Perl runtime in tam-clam.
- **Two languages in one line without a marker.** reject (future); this is
  the ambiguity xonsh also struggles with (see `xonsh.md`).
- **Historical, unmaintained code as a base.** reject.

## Where to look

- `https://github.com/gnp/psh` — CSV verification notes: primary repo not opened.
