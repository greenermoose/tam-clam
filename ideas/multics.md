# Multics shell

*Source basis: Starter notes from CSV survey 2026-12-19 (secondary sources); check before acting*

## What it is

- **Era/language:** 1960s–2000 on Multics; PL/I and assembly
  (shell-specific details partial in the CSV).
- **Scope:** Glenda Schroeder's replaceable user-process shell
  (concept by Louis Pouzin): the shell is an ordinary program
  above the kernel, commands are subroutines, and active
  functions like `[working_dir]` return values inside a line.
- **Status:** Historical; last site 2000. **License:** proprietary,
  then Multics License (2007) per the CSV.

## Ideas worth taking

- **The shell is a replaceable user process, not kernel magic.**
  adopt (decided, PH01): `tam-clam` is just a program; `/bin/sh`
  fitness (PH06) is earned, never assumed by being built in.
- **Active functions: value-returning forms inside a command.**
  consider (PH05): `[working_dir]` is the ancestor of `$(...)`
  and of completion of values; our command substitution already
  covers the need without a second syntax.
- **Commands as subroutines in one namespace.** reject as the
  model here: POSIX pipelines of external programs speaking bytes
  (synthesis §10) beat one-address-space calls for composability.

## Things to avoid

- **PL/I monolith and total-system coupling.** The shell assumed
  the whole Multics machine; nothing here ports to a POSIX system.
- **Invention without Unix inheritance.** Multics ideas reached
  Unix filtered through Thompson and Bourne; copy the filtered
  forms, not the originals.

## Where to look

- CSV: https://web.mit.edu/multics-history/ (archive, not a repo).
