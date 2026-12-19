# ksh93 libshell/libast/libcmd

*Starter notes from CSV survey 2026-12-19. Check against source before acting. Library row of the ksh93 repo — see `ksh93.md` for the shell itself.*

## What it is

- **Language:** C. **License:** EPL-2.0 (CSV). **Duplicate-repo note:** same repo as `ksh93.md`.
- **Scope:** ksh93 as a dynamic library (libshell/libast/libcmd): a full shell
  embeddable in C programs, with loadable builtins (`builtin -f`).
- **Platform/status:** Linux/Android/macOS/BSD/illumos; active, stable 1.0.10 (2024, CSV).

## Ideas worth taking

- **Full shell as a library, proven in production:** embedding a complete
  shell in a C program is possible (CSV relevance note). consider (future)
  as evidence only — weight and a single-interpreter model are the warning.
- **Loadable builtins (`builtin -f`):** consider (future) as a study for
  optional tam-* builtins; our static builtin table (PH01–PH04, done) is
  simpler and safer for `/bin/sh` (PH06).

## Things to avoid

- **EPL-2.0 code and the libast/libcmd weight in tam-clam.** reject (code &
  dependency); C17 + `libtam` only, and UPSTREAM.md governs any future reuse.
- **Single-interpreter global-state library as an API model.** reject (future).

## Where to look

- `https://github.com/ksh93/ksh` — `src/libshell/`, `src/libast/`, `src/libcmd/` (same repo as `ksh93.md`; `builtin` docs).
