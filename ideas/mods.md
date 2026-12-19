# mods

*Source basis: Starter notes from CSV survey 2026-12-19 (secondary sources); check before acting*

## What it is

- **Language:** Go. **License:** MIT (per the CSV). Charm.
- **Scope:** An LLM client shaped as a Unix filter: prompt plus
  stdin goes in, model reply comes out, with saved conversations,
  roles and MCP support. OpenAI-compatible endpoints and LocalAI
  included.
- **Status:** Sunset/archived 2026-03-09 (per the CSV).

## Ideas worth taking

- **AI as a composable pipeline filter.** consider (PH05,
  helper-only): `producer | llm-helper "summarise" | consumer`
  respects bytes-in-pipes (synthesis §10) instead of fighting
  it; if Fred keeps such a helper, this is its shape.
- **Saved conversations as plain files.** consider (PH05):
  history you can read, grep and delete with ordinary tools
  beats a database; our own history discipline (PH03) agrees.

## Things to avoid

- **Building on a sunsetted tool.** reject as a dependency: an
  archived client is a design reference only; Tamlinux never
  fixtures its daily shell on a dead upstream.
- **MCP/role sprawl in a filter.** reject: a pipe component
  with a server framework inside it fails the small-core test
  (`thompson.md`) before it starts.

## Where to look

- CSV: https://github.com/charmbracelet/mods
