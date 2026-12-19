# dracut emergency shell

*Starter notes from CSV survey 2026-12-19. Check against source before acting.*

## What it is

- **Language:** shell and C. **License:** GPL-2.0 (CSV wording; treat as ideas-only until or-later terms are verified).
- **Scope:** initramfs generation with early/emergency shells controlled by
  `rd.shell`/`rd.break`/`rd.debug`, plus an `rdsosreport.txt` diagnostic dump.
- **Platform/status:** Linux initramfs; active. CSV notes a canonical-repo move (partial).

## Ideas worth taking

- **`rdsosreport`-style one-file diagnostic on failure:** collect the boot
  log, mounts, and config into one text file a human can carry away.
  consider (PH06); Tamlinux records should stay small (journal + one-line
  rollback), so adopt the *idea* sparingly — a generated report on demand,
  not saved log copies by default.
- **Named break points (`rd.break`) you can ask for on the kernel line.**
  consider (future) for Tamlinux boot debugging.

## Things to avoid

- **GPL-2.0 code reuse.** reject (code) until licence terms are verified;
  tam-clam is GPL-3.0-or-later.
- **Two initramfs systems' worth of complexity.** reject (PH06); Tamlinux
  on Arch inherits mkinitcpio's path — dracut/UKI is an alternative to note,
  not a second shell to support.

## Where to look

- `https://github.com/dracutdevs/dracut` — `dracut-emergency.sh`, `rdsosreport.sh`, `rd.*` options.
