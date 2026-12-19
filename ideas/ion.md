# Ion

*Source basis: CSV survey 2026-12-19, checked against the GitHub mirror
README 2026-12-19 (primary GitLab at gitlab.redox-os.org/redox-os/ion
returned HTTP 403). Starter notes — not read from source; check
before acting.*

## What it is

- **Language:** Rust. **License:** MIT per CSV and mirror README badge.
- **Scope:** Redox OS system shell, also Linux/Unix; work in progress,
  no release tarballs, syntax still subject to change. Non-POSIX:
  `let`/`end` blocks, `$` strings vs `@` arrays as distinct values,
  scoped variables, closures.

## Ideas worth taking

- **RFC process before syntax changes** (spec on the `rfcs` branch,
  manual generated per commit). adopt as process (done in spirit):
  our plans in `plans/` + `ROADMAP.md` gate language changes; no syntax
  lands without a written proposal.
- **Arrays as a first-class, distinct type** (`@files` always a
  list). adopt (done, PH04 indexed/associative arrays) with POSIX
  spelling, not Ion's sigils.
- **Block scoping/closures for variables.** consider (future): `local`
  (done, PH04) covers functions; lexical closures in core would break
  POSIX function semantics — keep out.
- **Stderr pipelines and pipelines as values** (CSV ideas). reject
  for the core: structured/value pipes rejected (synthesis §10);
  redirecting stderr stays POSIX `2>&1` (done, PH01).
- **Shell LSP / manual generated from builtins.** consider (future):
  generated help already exists (`help` builtin, done PH04); an LSP
  must not add threads/polling or a network service to the core.

## Things to avoid

- **Rust runtime and non-POSIX syntax, still-unstable grammar.**
  reject: C17+libtam, POSIX.1-2024, stability first.
- **Claiming performance over dash without benchmarks here.** reject
  as evidence: no numbers were checked for this note.

## Where to look

- CSV repo: https://gitlab.redox-os.org/redox-os/ion/ (403 on
  2026-12-19) — mirror README at https://github.com/redox-os/ion,
  `rfcs` branch, `manual/` (mdBook), `examples/`.
- Unresolved: current LSP status; whether scope/closure design survived
  to any release.
