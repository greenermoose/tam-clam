# Shell Genie

*Source basis: Starter notes from CSV survey 2026-12-19 (secondary sources); check before acting*

## What it is

- **Language:** Python. **License:** MIT (per the CSV). Dylan
  Castillo.
- **Scope:** An early generator: ask in English, get a command
  plus explanation, via a hosted backend or your own API key.
  Destructive-command warnings were a selling point.
- **Status:** Archived/unmaintained (per the CSV).

## Ideas worth taking

- **Command + explanation as one answer.** adopt as the shared
  pattern (PH05): every generator in this survey converges on
  it (`ai-shell.md`, `shellgpt.md`); treat explanation-before-
  execution as settled, not as Shell Genie's alone.
- **Warn on destructive commands.** adopt as a principle (PH05):
  a helper that grades risk and says so plainly (cf. `aish.md`)
  is doing the minimum; our own `lint` already warns on risky
  legal code (PH02, done) without any model at all.

## Things to avoid

- **A hosted backend between Fred and his shell.** reject: a
  third party's server in the command path is a privacy and
  availability dependency with no offline story.
- **An archived early tool as a plan.** reject as a source of
  anything but history: it marks where the genre started, and
  its explanation/confirmation pattern is now better documented
  by its successors.

## Where to look

- CSV: https://github.com/dylanjcastillo/shell-genie (mirrors
  partial, per the CSV).
