# Marcel

*Source basis: CSV survey 2026-12-19, checked against primary repo
README (master) 2026-12-19. Starter notes — not read from source;
check before acting.*

## What it is

- **Language:** Python. **License:** GPL-3.0 per CSV, marked "(partial)"
  — **unresolved**: confirm LICENSE (and GPL version/suffix) before
  any code use.
- **Scope:** Linux/macOS; active single-user project whose README
  openly warns of incompatible changes and discarded workspaces. Pipes
  carry Python values — builtin types plus `File`/`Process` objects —
  with no sublanguages (filter/process/format all in Python). Scripting
  goes through a Python API (`marcel.api` per CSV); workspaces persist
  env/properties (`env.pickle`, `properties.pickle`).

## Ideas worth taking

- **API-first pipelines.** reject the Python form; consider (future)
  the shape as Lua iterators: if Tamlinux ever exposes shell operations to
  Lua 5.5, an iterator/pipeline API modelled on Marcel operators (`ls |
  map …`) is cleaner than text scraping — outside the POSIX core,
  PH06 at earliest.
- **Workspace persistence done honestly** (README explains abandoning
  version migration rather than contorting the code). adopt as
  process warning (done in spirit): our history format (done, PH03)
  is append-only text records a reader can skip past when damaged;
  never pickle-like opaque state.
- **No sublanguages for filtering/formatting.** reject premise for
  POSIX shell: `grep`/`awk`/`sed` sublanguages are the bytes contract
  external commands speak (PH01).

## Things to avoid

- **Python runtime and pickle state.** reject both: no Python in
  Tamlinux repos; no opaque serialized shell state.
- **Single-user incompatible-change churn.** reject as a model for
  anything near `/bin/sh` (PH06).

## Where to look

- CSV repo: https://github.com/geophile/marcel — README (operators,
  workspaces, spawn/multiprocessing overhaul), `marcel.api` docs in repo.
- Unresolved: exact licence; API surface stability.
