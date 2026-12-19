# Wave Terminal

*Source basis: CSV survey 2026-12-19 plus primary README fetched
2026-12-19 (github.com/wavetermdev/waveterm); check before acting*

## What it is

- **Language:** Go + TypeScript/Electron. **License:**
  Apache-2.0 (primary README).
- **Scope:** A terminal/workspace, not a shell: tiled blocks
  (terminals, editors, browsers, AI assistants), command blocks
  isolating single commands, durable SSH sessions that survive
  disconnects, and Wave AI — bring-your-own-key (or local) —
  that reads terminal output and performs file operations with
  backup + approval.
- **Status:** Active, not archived (pace partial, per CSV).

## Ideas worth taking

- **Backup + approval before AI file operations.** adopt as a
  principle (PH05): any tool that acts on the user's files
  either stages a reversible change or asks first — the same
  rule as our one-line rollback points for privileged steps.
- **Command blocks: one command, one inspectable unit.**
  consider (PH05, terminal side): pairs with Warp's blocks
  (`warp.md`) as a tam-last reading aid; core shell unaffected.
- **Bring-your-own-key / local models.** consider only outside
  the core (PH05): a `tam-*` helper may honour the user's own
  endpoint; tam-clam itself stays offline either way.

## Things to avoid

- **Electron weight in the daily shell path.** reject for the
  core: C17 + libtam, text VT first; a workspace app is a
  separate tool Fred may or may not enjoy, never a dependency.
- **AI that reads scrollback uninvited.** reject by default:
  context is shown and consented (see `butterfish.md`), or the
  feature does not exist.

## Where to look

- CSV/primary: https://github.com/wavetermdev/waveterm/ (README:
  Wave AI, Durable SSH, block interface).
