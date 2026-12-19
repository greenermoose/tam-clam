# Prezto
*Starter notes from CSV survey 2026-12-19. Check against source before acting.*

## What it is

Shell (zsh), MIT (CSV: Partial language/status; Sorin Ionescu origin). Not a shell; a framework that wraps or extends a shell — modular zsh configuration (based on oh-my-zsh's form): modules disabled by default, explicit opt-in via runcoms, aimed at fast machines and minimal defaults.

## Ideas worth taking

- **Opt-in modules, disabled by default, explicit enable list** — **adopt the posture (PH05)**: tam-clam extras stay off until named (`set -o strict`, toggles); sensible defaults need no config (fish lesson, PH03) but nothing heavy loads silently.
- **'Fast on old hardware' as a stated constraint** — **adopt as a check (PH05/PH06)**: before adopting any interactive feature, measure startup/keystroke cost; reject features that need background work.

## Things to avoid

- **Whole runcom/module framework to configure the configuration** — indirection Fred must debug. reject; `~/.rc` (0.3.8) stays plain shell code.
- **Fork of framework sprawl with lighter defaults** — still sprawl. reject as model; take only the opt-in posture.

## Where to look

- https://github.com/sorin-ionescu/prezto — modules/runcoms structure. Starter notes; CSV flags Partial status — verify activity before citing.
