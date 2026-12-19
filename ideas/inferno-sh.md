# Inferno shell (sh, Peppé)

*Source basis: Starter notes from CSV survey 2026-12-19 (secondary sources); check before acting*

## What it is

- **Era/language:** Inferno OS, Third Edition 2001. Roger Peppé;
  earlier `mash` by Bruce Ellis. Limbo.
- **Scope:** An rc-ergonomics shell for a small VM: blocks as
  values, loadable builtin modules inside the VM, and a tiny
  variant for constrained devices.
- **Status:** Historical. **License:** MIT relicence 2021
  (partial, secondary, per the CSV); no repo verified.

## Ideas worth taking

- **Loadable builtins as modules.** reject the mechanism, keep
  the boundary lesson: synthesis §9 already bans dynamic modules
  (against zsh's `zmodload`); builtins ship in the one C17 +
  libtam binary, versioned with the shell.
- **Blocks as values.** reject: POSIX compound commands are
  statements, not first-class values; making them values is a
  new language (synthesis §10), however elegant in a VM.
- **A tiny variant for small machines.** consider (PH06): if a
  stripped `tam-clam` ever matters, it is a build-time option
  of this tree — never a second dialect to test forever.

## Things to avoid

- **The VM itself.** reject: Inferno's Limbo runtime is a large
  private runtime (synthesis §10) against "C library and libtam"
  only. Ideas may pass; the runtime does not come with them.
- **rc ergonomics as a Trojan horse.** `if not` and friends were
  rejected in `rc.md`; wrapping them in a VM changes nothing.

## Where to look

- CSV: no public repo found (partial). Compare `rc.md` for the
  ergonomics at their Unix source, and `es.md` for first-class
  functions without a VM.
