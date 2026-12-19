# NuttX NSH

*Starter notes from CSV survey 2026-12-19. Check against source before acting.*

## What it is

- **Language:** C. **License:** Apache-2.0.
- **Scope:** the NuttShell (NSH) for the NuttX RTOS: included commands,
  simple scripting, and builtin apps, over console/telnet/USB variants. Not POSIX.
- **Platform/status:** RTOS/microcontrollers; active (CSV; version secondary/partial).

## Ideas worth taking

- **Builtin apps registered once, callable as commands and from scripts:**
  the "export a function, get a command" model in a full RTOS shell.
  consider (future) alongside `letter-shell.md` for any tam-* debug console.
- **Console transport variants behind one shell:** useful rescue-console
  checklist (serial/network/USB). consider (future); not tam-clam core (PH06).

## Things to avoid

- **NSH scripting dialect in tam-clam.** reject; POSIX.1-2024 is the contract.
- **RTOS/single-address-space assumptions.** reject (PH06); tam-clam is a
  process-creating shell on full Linux.

## Where to look

- `https://github.com/apache/nuttx-apps.git` (CSV URL) — `nshlib/`, builtin-app registration.
