# microrl / microsh

*Starter notes from CSV survey 2026-12-19. Check against source before acting.*

## What it is

- **Language:** C99. **License:** not verified (partial — unresolved).
- **Scope:** microrl is a micro readline for embedded targets (VT100 history
  and completion via callbacks, callback I/O); microsh is a tiny interpreter
  on top of it. microsh repo (CSV): `https://github.com/dimmykar/microsh.git`.
- **Platform/status:** embedded AVR to Cortex-M; original stopped 2017, remaster later (partial).

## Ideas worth taking

- **Line editor fully separated from execution, driven by callbacks:**
  consider (future) as the minimal shape for a serial/rescue console —
  tam-clam's editor is `libtam`-based and far richer (done, PH03), so this
  is a floor/reference, not a model to copy.
- **Callback progress/completion hooks:** consider (future) for embedding a
  line editor in a tam-* tool without pulling in the whole shell.

## Things to avoid

- **Unverified licence and stopped upstream.** reject (code) until resolved;
  ideas only.
- **Embedded single-task assumptions in tam-clam.** reject (PH06).

## Where to look

- `https://github.com/Helius/microrl` (CSV) and `https://github.com/dimmykar/microsh.git` (CSV note).
