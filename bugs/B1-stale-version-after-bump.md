# B1: an incremental build reports the old version after VERSION changes

- **Status:** Confirmed
- **Severity:** low
- **Affected versions:** 0.4.5 to 0.4.7 at least; the Makefile rule is
  older
- **Fixed in:**
- **Reported:** 2026-11-30, Claude Opus 5.5
- **Found by:** the libtam 0.20.7 consumer upgrade (libtam work/W36),
  while bumping 0.4.5 to 0.4.6

## What happens

After VERSION changes, `make` relinks nothing that matters and
`build/tam-clam --version` still prints the old number. A development
install made this way (`make install PREFIX=$HOME/.local`) reports the
wrong version, which makes test and acceptance records wrong.

## What should happen

Changing VERSION rebuilds every object compiled with `-DTC_VERSION`, so
`--version` always matches VERSION.

## Steps to reproduce

1. `make` in a clean checkout; `build/tam-clam --version` prints the
   VERSION number (for example 0.4.5).
2. Change VERSION (0.4.6) and run `make` again.
3. `build/tam-clam --version` still prints 0.4.5. `make clean && make`
   prints 0.4.6.

## Cause

`Makefile` puts `-DTC_VERSION='"$(VERSION)"'` in CFLAGS (line 25), but
the pattern rule `$(B)/%.o: src/%.c` (line 57) depends only on the
source and its `-MMD` headers, not on VERSION. The objects that use
TC_VERSION (src/main.c, src/prompt.c, src/edit/edit.c) are not rebuilt.

## Proposed fix

Put the version where make can see it change, as tam-data does
(`src/version.h: VERSION`):

- Preferred: generate `$(B)/tc_version.h` from VERSION with a rule
  that depends on VERSION, include it from the three files instead of
  using -DTC_VERSION, and list it as an order dependency so `-MMD`
  tracks it. Only those three objects rebuild on a bump.
- Smaller alternative: add `VERSION` as a prerequisite of
  `$(B)/main.o $(B)/prompt.o $(B)/edit/edit.o` (and the test objects
  that compile them), keeping -DTC_VERSION.
- Add a check to `make test` that `build/tam-clam --version` equals
  VERSION, as tam-atom's test does for atom-demo.

## Fix and verification
