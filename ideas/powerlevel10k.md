# Powerlevel10k
*Starter notes from CSV survey 2026-12-19. Check against source before acting.*

## What it is

Shell (zsh) plus gitstatus backend, MIT with bundled parts (CSV: Partial licences). Not a shell; a framework/theme that wraps or extends a shell — a zsh prompt theme: async git segment (gitstatus daemon), instant prompt (cached prompt shown before rc finishes), config wizard, transient prompt. CSV notes very limited support/no new features.

## Ideas worth taking

- **Transient prompt** (collapse executed command to one line, keep full prompt for editing) — **consider (PH05/future)**: pure renderer behaviour in tam-clam's editor, no daemon. High value on long lines/verbose prompts.
- **Config wizard idea** — **reject heavy form, consider light (PH05)**: a `help`-linked sample `~/.rc`/PS1 in docs beats an interactive wizard writing config.
- **Readable generated config** — **adopt principle**: anything tam-clam writes for the user must be plain, commented shell/POSIX text. (Prompt segments themselves: see starship.md; right prompt done 0.2.5.)

## Things to avoid

- **Instant prompt caching a stale prompt while rc still runs** — hides rc errors and lies about state. reject.
- **gitstatus daemon / async prompt segments** — background process/threads forbidden. reject; any git segment must be synchronous, bounded, and usually off.
- **Wizard + Nerd Font dependency** — reject (see starship.md).

## Where to look

- https://github.com/powerlevel10k — README, instant-prompt/wizard docs, `gitstatus/`. Starter notes; bundled licences Partial — verify.
