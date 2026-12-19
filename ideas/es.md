# es

*Source basis: CSV survey 2026-12-19 plus primary README fetched
2026-12-19 (github.com/wryun/es-shell); paper not re-read, check
before acting*

## What it is

- **Language:** ANSI C. **License:** public domain (README:
  "Es is in the public domain"; derived from Byron Rakitzis's
  public-domain rc). **Status:** 1990s original; releases ceased
  1997, kept alive by the wryun revival fork.
- **Scope:** "extensible shell" by Paul Haahr and Byron Rakitzis,
  built on rc (`rc.md`): first-class functions and lambdas,
  lexical scope, exceptions, and the shell's own primitives —
  pipe, redirection, path search — implemented as replaceable
  functions.

## Ideas worth taking

- **Every shell operation is a function you can replace.** Pipes,
  redirections and command lookup call hookable functions
  (`%pipe`, `%create`, `%pathsearch`). consider (PH05) a few
  well-chosen hooks (command not found, before/after each
  command), not all of them — see below.
- **Exceptions** (`throw`/`catch`) for errors. consider together
  with Oils' `try` (synthesis §2); only as an opt-in strict-mode
  spelling, never as POSIX-core syntax.
- **A tiny C core under a functional surface.** adopt as a
  ceiling marker (decided): es shows how far replaceable
  primitives go before trust erodes — our answer is libtam plus
  a handful of named hooks, not `%`-everything.

## Things to avoid

- **Hooking everything.** A user can replace any operation, so
  no operation can be trusted; debugging a script means first
  asking which shell it is running under. reject the full
  primitive zoo.
- **The rc/es language itself.** reject (synthesis §10, already
  rejected): first-class functions and lambdas are a new
  non-POSIX language, however clean. POSIX.1-2024 core decided
  by Fred stands.

## Where to look

- CSV/primary: https://github.com/wryun/es-shell (README,
  `initial.es`, `docs/`); Haahr and Rakitzis, "Es: A shell with
  higher-order functions" (USENIX 1993) — note the fork README's
  warning that ERRATA supersedes parts of the paper.
