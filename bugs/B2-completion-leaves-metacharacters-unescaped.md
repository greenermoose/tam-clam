# B2: Tab completion leaves shell metacharacters in file names unescaped

- **Status:** Verified
- **Severity:** critical
- **Affected versions:** 0.2.3 to 0.4.9
- **Fixed in:** 0.4.10
- **Reported:** 2026-12-21, Fred
- **Found by:** daily use

## What happens

Tab completion escapes only spaces and tabs in a completed file name.
Completing `~/Downloads/report-2026-12-21 (1).md` inserts
`report-2026-12-21\ (1).md`, and running the line fails with
`tam-clam: syntax error: unexpected (`.

Severity is critical because the same gap can run a command other than
the one written: a file named `a;b` or `x&y` completes with a bare `;`
or `&`, which ends the command there. This follows from reading the
0.4.9 code; it was not run.

## What should happen

A completed word is safe to use as-is: every character that is special
in an unquoted word is escaped.

## Steps to reproduce

1. `: > '/tmp/doc (1).md'`
2. Type `rm /tmp/doc` and press Tab.
3. 0.4.9 inserts `/tmp/doc\ (1).md`; Enter reports a syntax error.

## Cause

`escape_spaces()` in `src/complete/complete.c` escaped only ' ' and
'\t', and the lookup removed only `\ ` escapes from the typed prefix.

## Fix and verification

Commit a1bb2bf (0.4.10): `escape_word()` backslash-escapes quotes,
backslash, `$`, `&`, `|`, `;`, `<`, `>`, parentheses, brackets, braces,
`*`, `?`, `!`, `#` and a `~` that begins a name (not `=`, so
`VAR=/pa<Tab>` stays an assignment); the lookup removes any backslash
escape. 0.4.13 (01af167) reads quotes and variables too and quotes names
inside quotes to match.

Regression test: `tests/test_complete.c`, the `doc (1)&$x.md` checks,
which fail on 0.4.9 (3 checks) and pass on 0.4.10.

Verified 2026-12-21 by Fred in tam-clam 0.4.14 (the development build in
~/.local/bin): Tab completion of a file name with "(1)" works.
