# Zoidberg

*Starter notes from CSV survey 2026-12-19. Check against source before acting.*

## What it is

- **Language:** Perl. **License:** same terms as Perl (CSV wording; exact terms unresolved).
- **Scope:** a modular Perl login shell with CMD/PERL contexts (modes),
  plugins, and an rc file written in Perl. **Platform:** GNU/Linux/Unix.
- **Status:** old (0.981).

## Ideas worth taking

- **Named contexts/modes with plugins per mode:** the prompt says which
  world you are in, and each world loads its own commands. consider (future)
  if tam-clam ever has a Lua mode — mode must be visible and switchable in
  one keystroke (cf. `julia-repl.md`), not inferred.
- **rc as code in the host language.** reject for tam-clam core (done in
  POSIX form, PH04: `~/.rc` loading, 0.3.8); a Perl rc is not portable to
  system scripts (PH06).

## Things to avoid

- **Perl runtime and plugin sprawl.** reject; complexity warning — a modular
  everything-shell becomes unmaintainable and slow to start.
- **Old, unmaintained base.** reject.

## Where to look

- `https://github.com/jberger/Zoidberg` — CMD/PERL contexts and plugins.
