# letter-shell

*Starter notes from CSV survey 2026-12-19. Check against source before acting.*

## What it is

- **Language:** C99. **License:** MIT (CSV; verify before reuse).
- **Scope:** a bare-metal/RTOS shell (UART console) where C functions are
  exported as commands (`SHELL_EXPORT_CMD`), registered via the linker, with
  completion, users, and permissions. **Status:** v3.1.2 (2021); later pushes partial.
- **Platform:** bare metal/RTOS/UART — not Linux, not POSIX.

## Ideas worth taking

- **Export a C function, get a command** (linker-section registration):
  consider (future) for a tam-* developer/debug console — the fastest path
  from a C helper to a callable command, with no registration boilerplate.
- **Users/permissions in a tiny console:** consider (future) only as a
  checklist if a rescue console ever faces untrusted input.

## Things to avoid

- **Linker-magic registration in tam-clam core.** reject (PH06); explicit
  builtin tables are auditable and portable in a way section tricks are not.
- **Bare-metal I/O assumptions.** reject for tam-clam; full Linux, `libtam` tty.

## Where to look

- `https://github.com/NevermindZZT/letter-shell` — `SHELL_EXPORT_CMD` macros, linker script examples (CSV: README not opened — verify).
