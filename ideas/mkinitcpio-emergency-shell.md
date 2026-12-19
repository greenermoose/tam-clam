# mkinitcpio emergency shell

*Starter notes from CSV survey 2026-12-19. Check against source before acting.*

## What it is

- **Language:** shell (ash/Bash scripts). **License:** GPL-2.0-only — ideas only, no code reuse.
- **Scope:** Arch initramfs `/init` (an ash script), hooks, `launch_interactive_shell`,
  emergency hooks, and the PID 1 fallback shell. **Platform:** Arch initramfs.
- **Status:** active (CSV notes v42.2 tag). Principal per CSV: Arch mkinitcpio project (partial).

## Ideas worth taking

- **The PID 1 fallback is a plain ash shell with a clear path in:** when init
  fails, drop to a shell instead of a hang. adopt (PH06) as a compatibility
  requirement — Tamlinux inherits this path on Arch, so ash-compatible
  scripts and a working fallback shell must never break.
- **Hooks that can open an emergency shell mid-boot at a named point.**
  consider (PH06) as the model for any Tamlinux boot-debug hook.

## Things to avoid

- **GPL-2.0-only code in tam-clam.** reject (code); ideas only. tam-clam is
  GPL-3.0-or-later, and GPL-2.0-only cannot be combined.
- **Depending on interactive-shell features in `/init` scripts.** reject
  (PH06); emergency paths must run in a minimal non-interactive ash.

## Where to look

- `https://gitlab.archlinux.org/archlinux/mkinitcpio/mkinitcpio/-/tree/master` — `init`, `functions`, hooks.
