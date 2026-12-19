# rc (Plan 9)

*Source basis: CSV survey 2026-12-19, checked against primary repo/docs 2026-12-19.*

## What it is

- **Language:** C. **License:** unresolved in the CSV ("Discrepant
  ZLIB/MIT/NOASSERTION (partial)"): Plan 9 is MIT-licensed since 2021;
  Byron Rakitzis's Unix rc has its own permissive licence. Check the
  tree before any use; ideas only until resolved.
- **Scope:** Tom Duff's shell for Plan 9, a clean redesign of the Bourne
  shell. Maintained low-key; living in 9front/plan9port. Developers:
  Tom Duff (Plan 9); Byron Rakitzis (Unix). Repo:
  `https://github.com/rakitzis/rc`.

## Ideas worth taking

- **No rescanning of values.** A variable's value is a list and is never
  split or globbed again when used. This removes the commonest POSIX
  scripting bug (unquoted expansion) by construction. — adopt (done,
  PH04 0.3.3 as the meaning of our `simple_word_eval` strict mode).
- **List variables.** `$path` is a list, so `PATH`-style colon strings
  and word-splitting pain disappear. Our arrays (PH04) are the POSIX-
  shaped version of the same answer. — adopt (done, PH04 0.3.0).
- **One quoting rule:** only single quotes, with `''` for a quote inside.
  reject for the POSIX language, but it shows how simple quoting can be.
- **`if not`** instead of `else`, and a grammar small enough to fit on a
  page. reject the syntax; keep the lesson that a small grammar is a
  correct grammar. Our parser staying hand-written recursive descent
  (PH01) is that lesson applied.
- **Pluggable line editor.** rc's editor is a separate program; the
  shell never owns terminal details. libtam already plays that role for
  tam-clam, so the separation is adopted in better form. — adopt
  (done, PH03 0.2.0 via libtam).
- **Clean errors from a small grammar.** When the whole language fits
  on a page, error messages can name the exact rule broken. A PH06
  nicety for `--lint` messages. — consider (PH06).

## Things to avoid

- **Incompatibility with sh.** rc never runs sh scripts, so it can never
  be `/bin/sh`. reject as a language (PH06 fitness is the whole point
  of tam-clam).
- **List-only expansion as default.** Correct for new scripts, fatal
  for the existing script base PH06 must run.

## Where to look

- Tom Duff, "Rc - The Plan 9 Shell"; `https://github.com/rakitzis/rc`.
