# PowerShell (pwsh)

*Source basis: CSV survey 2026-12-19, checked against primary repo
README 2026-12-19. Upgraded starter notes — not read from source;
check before acting.*

## What it is

- **Language:** C# on .NET. **License:** MIT.
- **Scope:** Windows/Linux/macOS; active 7.x. Microsoft's automation
  shell/framework: object pipelines (cmdlets pass .NET objects), Verb-Noun
  cmdlet naming, separate formatting vs data views, JSON/CSV/XML and REST
  support, and remoting (CSV) — with a hard stop at native executables,
  where bytes/text resume.

## Ideas worth taking

- **`-WhatIf` / `-Confirm` dry-run convention** on mutating
  commands. consider (future): tam-clam has almost no destructive builtins
  today; if one appears (PH05 dogfooding), a `--dry-run`-style flag in
  POSIX spelling beats importing PowerShell parameters into POSIX syntax.
- **Errors as inspectable records** (failing command, position,
  category, kept in a list). consider (future): a `$TC_LAST_ERROR`-style
  record (message/file/line) is not built in `src/` (checked 2026-12-19);
  keep it a plain record, not an object pipeline.
- **Consistent Verb-Noun names.** reject for POSIX builtin names
  (compatibility); adopt the consistency pressure only for new
  tam-clam-only builtins (done in spirit: `abbr`, `help`, PH04).
- **Formatting separated from data.** adopt in spirit (done where
  applicable): builtins emit plain lines; colour/table rendering is
  the editor's/display's job, never the pipe format (cf. `nushell.md`).

## Things to avoid

- **.NET runtime and start-up weight.** reject: C17+libtam only;
  poor fit for old hardware and `/bin/sh` duty (PH06).
- **Objects in pipes.** reject (synthesis §10): native-boundary
  conversion cost is exactly what Nushell/PowerShell pay and POSIX avoids.
- **Remoting/network execution in core.** reject: no network in
  tam-clam core.

## Where to look

- CSV repo: https://github.com/PowerShell/PowerShell — README,
  `about_CommonParameters` help topic (`-WhatIf`/`-Confirm`), RFC repo
  (powershell-rfc) for design decisions.
- No local clone read for this note.
