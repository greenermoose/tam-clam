# libdash

*Verified against the primary README (raw.githubusercontent.com/binpash/libdash/master/README.md) fetched 2026-12-19. README confirms: dash fork as a linkable library, Python/OCaml bindings, JSON AST via `shell_to_json`/`json_to_shell`, `parsecmd_safe` in `parser.c`, and locale-dependent lexing (`LC_CTYPE`/`CTLMBCHAR`/`CTLESC`).*

## What it is

- **Language:** C (dash core), with Python and OCaml bindings. **License:** BSD-3 for bindings; mixed dash/GPL note (CSV) — audit unresolved before any reuse.
- **Scope:** dash retrofitted as a library whose primary use is parsing shell
  scripts to an AST and back. **Platform:** Linux/macOS. **Status:** active 0.5.3 (CSV).

## Ideas worth taking

- **Retrofit a real shell's parser into an AST service:** round-trip tests
  (`test/round_trip.sh`) prove parse→print→parse stability. adopt (PH06) as
  the test model for tam-clam's parser and `--lint`: if our AST cannot print
  back an equivalent script, the AST is wrong.
- **JSON AST as the interchange shape** (`shell_to_json`/`json_to_shell`):
  consider (PH06) for feeding `tam-pane`/`tam-last` and external linters;
  our own AST need not be JSON internally.
- **Locale honesty:** the same script parses differently under `C` vs a UTF-8
  locale, and libdash does not hide it. adopt (PH06) — tam-clam's byte-core
  lexer must document its locale behaviour as a feature, not a surprise.

## Things to avoid

- **Python/OCaml bindings or autotools/libtool build in tam-clam.** reject;
  C17 + `libtam`, plain `make`. No Python in Tamlinux repos.
- **Mixed-licence dash code copied without per-file audit.** reject until
  audited (see UPSTREAM.md rules).

## Where to look

- `https://github.com/binpash/libdash` — `parser.c` (`parsecmd_safe`), `python/rt.py`, `ocaml/shell_to_json.ml`, `test/round_trip.sh`.
