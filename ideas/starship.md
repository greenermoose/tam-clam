# Starship
*Source basis: CSV survey 2026-12-19, checked against primary repo 2026-12-19.*

## What it is

Rust, ISC (CSV: Partial principal). Not a shell; a tool/framework that wraps or extends a shell — a cross-shell prompt generator. The shell calls `starship prompt` at each `precmd`, passes exit status/cwd/jobs, and draws the returned string in `PS1`/`RPROMPT` hooks. Modules (directory, git, language versions, status) are configured in TOML.

## Ideas worth taking

- **Modular prompt segments with per-module timeouts/cache** — directory truncation, git state, exit-status colour as independent, disableable segments. **adopt the segment idea in tam-clam's own prompt (PH05)**: PH03 already has `PS1` escapes, right prompt and `precmd`/`preexec` (0.2.5); segments belong in that expansion, not an external binary.
- **Status-aware colouring** (success/failure, read-only cwd) — cheap signal at a glance. **consider (PH05)** as `PS1` escapes/builtin helpers, drawn only from state tam-clam already has.
- **No mandatory icon font** — CSV notes it; prompts must degrade to plain text. **adopt (PH05)**: longest-path truncation like the default prompt's PH04 cwd work, never glyphs.
- **Cross-shell config format (TOML)** — **reject for tam-clam**: config is shell code (`~/.rc`, `PS1`); a second parser/format is sprawl.

## Things to avoid

- **External Rust binary invoked per prompt** — a fork+exec per keystroke cycle, plus `libtam`+libc-only rule forbids it as a component. reject as dependency; take only the segment design.
- **Hundreds of language-version modules** scraping files/toolchains — slow, brittle, mostly irrelevant to a POSIX core. reject.
- **Mandatory Nerd Font icons** — illegible on a plain VT. reject.

## Where to look

- https://github.com/starship/starship — `starship prompt`, module docs/config reference at starship.rs/config/. CSV row is Partial (principal); recheck licence/maintainers before quoting.
