# B3: Tab picks one of several matches instead of stopping at their common part

- **Status:** Verified
- **Severity:** medium
- **Affected versions:** 0.2.3 to 0.4.11
- **Fixed in:** 0.4.12
- **Reported:** 2026-12-21, Fred ("weirdness that is hard to describe")
- **Found by:** review of the completion code on Fred's report

## What happens

Four faults, all breaking the rule that Tab completes as far as every
match allows and never chooses among them:

1. With several matches and nothing more in common, the first Tab put
   the first match on the line (Shift+Tab the last). Tab after `pick-`,
   with `pick-one` and `pick-two`, typed `pick-one`; Tab on an empty
   argument typed the first file in the folder.
2. The common part could end on the backslash of an escape: `foo bar`
   and `foo(x)` escape to `foo\ bar` and `foo\(x\)`, which share
   `foo\`.
3. The common part could end inside a UTF-8 character: `café` and
   `cafè` share the lead byte of the accented letter.
4. Past 512 matches the list was cut off, and its common part, taken
   from the kept matches only, could be longer than that of all
   matches.

The workaround was to read the line before pressing Enter.

## What should happen

One match: complete it. Several: insert only what they all share, list
them, and choose none; a further Tab or Shift+Tab steps through them.
The shared part never ends mid-escape or mid-character, and an
incomplete list inserts nothing.

## Steps to reproduce

1. `mkdir /tmp/pk && : > /tmp/pk/pick-one && : > /tmp/pk/pick-two`
2. Type `ls /tmp/pk/pick-` and press Tab.
3. 0.4.11 shows `ls /tmp/pk/pick-one`; it should still show
   `ls /tmp/pk/pick-` with both names listed.

## Cause

`run_complete()` in `src/edit/edit.c` applied the first (or last) item
when the common prefix added nothing. `tc_comp_common_prefix()` in
`src/complete/complete.c` compared bytes with no regard for escapes or
UTF-8, and the list had no record of being truncated.

## Fix and verification

Commit 9cc59e7 (0.4.12). The first Tab with several matches inserts the
common prefix only and selects nothing. The common prefix backs off
UTF-8 continuation bytes and an unpaired trailing backslash. The list
records `truncated`, its common prefix is then 0, and the menu says
"first 512".

Regression tests: `tests/pty/test_pty.c` cases C5 to C7 (C6 and C7 fail
on 0.4.11), and `test_common_prefix_boundaries` and
`test_truncated_list` in `tests/test_complete.c`.

Verified 2026-12-21 by Fred in tam-clam 0.4.14 (the development build in
~/.local/bin): Tab after "pick-", with pick-one and pick-two, leaves
"pick-" and lists both (fault 1). Faults 2 to 4 rest on the unit tests.
