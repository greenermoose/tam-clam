# Zephyr shell subsystem

*Starter notes from CSV survey 2026-12-19. Check against source before acting.*

## What it is

- **Language:** C. **License:** Apache-2.0.
- **Scope:** an RTOS console shell: command trees defined by macros across
  many instances, over UART/USB/Telnet/RTT transports, with completion and
  history. Not a POSIX shell. **Platform:** RTOS/microcontrollers.
- **Status:** active (CSV).

## Ideas worth taking

- **Command tree + transport separation:** commands are a tree; the wire
  (serial, USB, network) is pluggable underneath. consider (future) only if
  Tamlinux ever needs a serial/rescue console for tam-* tools — tam-clam
  itself targets a full-Linux terminal (PH06), where `libtam` already owns transport.
- **Multi-instance registration:** the same command set instantiated several
  times. reject for tam-clam; one shell, one instance model (PH01–PH04, done).

## Things to avoid

- **Macro-defined command trees as shell syntax.** reject; RTOS consoles are
  not scriptable POSIX shells and must not leak into tam-clam's grammar.
- **RTOS assumptions (no processes, no files) in tam-clam.** reject (PH06).

## Where to look

- `https://github.com/zephyrproject-rtos/zephyr` — `subsys/shell/`, command registration macros.
