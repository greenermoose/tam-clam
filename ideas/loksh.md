# loksh

*Source basis: CSV survey 2026-12-19, checked against primary repo/docs 2026-12-19.*

## What it is

- **Language:** C. **License:** "same license as the upstream code it is
  based on" (its README); the CSV records "Public domain/ISC (partial)"
  and flags a licence discrepancy — unresolved here, so ideas only.
- **Scope:** a Linux-only port of OpenBSD's `ksh`, by dimkr and OpenBSD
  developers. Unlike oksh it targets exactly one platform, follows
  upstream closely, keeps the diff to a minimum (its README links the
  upstream comparison), and adds no extra features — explicitly to
  reduce security risk and fit resource-constrained systems. Active.
  Repo: `https://github.com/dimkr/loksh`.

## Ideas worth taking

- **Single-platform targeting shrinks the shim.** loksh drops the BSD
  compatibility layer oksh must carry, because Tamlinux-like systems
  are one platform (Linux/glibc) too. tam-clam already assumes that;
  loksh is the proof the assumption pays for itself in code size.
  — adopt (done, PH01 dependency stance: libc + libtam only).
- **Minimal diff from upstream as a security policy.** "No extra
  features" is a stated risk decision, reviewed in public diffs.
  Tam-clam's version: every PH04 extra had to earn its place against
  PH06 fitness, and anything without a script base stays out.
  — adopt (done, PH04 gatekeeping habit).
- **Restricted shell modes** (CSV `tamlinux_relevance`: "restricted
  mode for resale"): a mode that refuses dangerous builtins/options
  for untrusted or kiosk use. Tamlinux has no resale shell today, but
  a `--lint`-adjacent restricted mode for running downloaded scripts
  is the same shape. — consider (future; needs Fred's view).
- **Meson/Ninja build** is loksh's choice, not ours; noted only to
  reject the churn of switching tam-clam off plain Make. — reject.

## Things to avoid

- **Copying the upstream-diff model literally.** tam-clam is a fresh
  shell, not a port; the transferable part is minimalism, not the
  workflow.
- **Unresolved licence.** Do not take code until the discrepancy the
  CSV flags is settled from the tree itself.

## Where to look

- `https://github.com/dimkr/loksh` README; its upstream-comparison
  diff for the size of the Linux shim.
