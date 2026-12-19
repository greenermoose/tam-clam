# tclsh

*Verified against the primary Tcl README (raw.githubusercontent.com/tcltk/tcl/master/README.md) fetched 2026-12-19. Licence terms are in the repo's `license.terms`, not the README.*

## What it is

- **BOUNDARY as a shell:** Tcl is an embeddable command language; `tclsh` is
  its REPL. The README confirms Tcl is for "powerful command languages for
  applications" and `tclsh.1` documents the shell program.
- **Language:** Tcl, C implementation. **License:** BSD-style Tcl/Tk (per `license.terms` — check before any reuse).
- **Platform/status:** Linux/Unix/Windows/macOS; active Tcl 9.x (CSV).

## Ideas worth taking

- **Closest historical parallel to Lua:** a small embeddable command language
  with a C API, used both as a scripting shell and inside applications.
  consider (future) as the precedent study for a Lua face in tam-clam —
  including its mistakes (below).
- **Uniform substitution, stated once:** everything is a command; `$`, `[...]`,
  `\` mean the same everywhere. adopt (done, PH01–PH02) in our POSIX form:
  one expansion rule set, documented in the grammar, not per-context surprises.
- **Environment as an array (`env`), `.tclshrc` startup:** consider (future)
  only for a Lua mode's startup/config spelling.

## Things to avoid

- **Tcl runtime in tam-clam.** reject; Lua 5.5 is Tamlinux's embedding language.
- **Everything-is-a-string without quoting discipline.** reject (PH06);
  POSIX quoting must stay explicit and lintable (`--lint`, done PH02).

## Where to look

- `https://github.com/tcltk/tcl` — `doc/Tcl.n`, `doc/tclsh.1`, `license.terms`.
