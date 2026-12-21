# B4: Tab after a ')' or '>' that follows a word hangs the shell

- **Status:** Verified
- **Severity:** critical
- **Affected versions:** 0.2.3 to 0.4.12
- **Fixed in:** 0.4.13
- **Reported:** 2026-12-21, Claude Opus 5.5
- **Found by:** a new completion test that typed `ls $(echo x)/al`

## What happens

Pressing Tab with a separator directly after a word earlier on the
line, as in `ls $(echo x)/al` or `echo x>/tm`, sends the line editor
into an endless loop. The shell stops responding and the terminal
session is lost.

## What should happen

Tab returns promptly in every case, with completions or with none.

## Steps to reproduce

1. Type `ls $(echo x)/al` and press Tab.
2. 0.4.12 never returns. This was observed: the unit test calling
   `tc_complete()` with that line ran for 9 minutes until stopped, and
   gdb showed it looping in the token scan. The `echo x>/tm` form takes
   the same path in the code but was not run on 0.4.12.

## Cause

The token scan in `tc_complete()` (`src/complete/complete.c`) starts
each token at the current position and stops at the first unquoted
separator. When the token began with a separator (the `)` after
`echo x`, or the `>` after `x`), the scan stopped at once, the position
did not advance, and the outer loop repeated forever.

## Fix and verification

Commit 01af167 (0.4.13): a separator that begins a token is stepped
over. Regression tests in `test_quotes_vars_midword`
(`tests/test_complete.c`): `ls $(echo x)/al` returns, and `echo x>DIR/al`
completes the file after `>`. Afterwards 120,000 random lines and cursor
positions, run through `tc_complete()` under ASan and UBSan with a
2-second watchdog per call, gave no hang and no error (a throwaway
harness, not kept).

Verified 2026-12-21 by Fred in tam-clam 0.4.14 (the development build in
~/.local/bin): Tab after "echo x>/tm" completes and the shell keeps
responding.
