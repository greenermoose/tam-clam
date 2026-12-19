# Crush

*Source basis: CSV survey 2026-12-19, checked against primary repo
README (master) 2026-12-19. Starter notes — not read from source;
check before acting.*

## What it is

- **Language:** Rust. **License:** MIT per CSV (verification "Partial:
  attribution secondary" — confirm LICENSE before code use). Principal
  per CSV: Axel Liljencrantz (also fish's originator — do not confuse
  repos).
- **Scope:** Linux/macOS; active development, no releases (CSV). A
  typed shell/programming-language hybrid: type system, closures,
  lexical scoping, pattern matching, namespaces, typed row builtins,
  background jobs. Build deps are heavy (OpenSSL, protobuf, dbus/systemd
  per README). Native commands can be installed per-user and optionally
  setuid-root (e.g. `$host.procs`) — a security surface README itself
  guards with path checks.

## Ideas worth taking

- **Docs generated from the running binary** (searchable builtin
  reference built from `crush` itself). adopt in spirit (done, PH04):
  our `help` builtin ships with the shell; generating reference from
  the binary prevents doc/code drift — worth doing for any future
  Lua API surface too.
- **Closures/lexical scoping/namespaces as language feel.** reject in
  core: POSIX functions + `local` (done, PH04) keep scripts portable;
  closures belong to Lua scripts in Tamlinux, not sh.
- **Pattern matching.** consider (future) only as `--lint` diagnostics
  for `case` misuse; no new pattern syntax in core.
- **Typed row builtins.** reject for core pipes (synthesis §10),
  same verdict as `nushell.md`.

## Things to avoid

- **Rust + OpenSSL/protobuf/dbus build weight; setuid native
  commands.** reject both: C17+libtam only, one-step `make install`,
  and no privilege-escalating extensions in a `/bin/sh` candidate (PH06).
- **No-release churn.** reject as a model.

## Where to look

- CSV repo: https://github.com/liljencrantz/crush — README
  (build deps, setuid install flow), `docs/overview.md`,
  `docs/language_reference.md`, `docs/config.md`, generated builtins page.
- Unresolved: licence header; row-type rules; setuid safety model
  in full.
