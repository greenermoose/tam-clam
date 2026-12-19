# Babashka (bb)

*Starter notes from CSV survey 2026-12-19. Check against source before acting.*

## What it is

- **BOUNDARY — not a shell.** A fast native Clojure scripting tool
  (SCI/GraalVM) with batteries for fs/process/cli, tasks, and pods.
- **Language:** Clojure. **License:** EPL (version unspecified in CSV — partial).
- **Platform/status:** Linux/macOS/Windows; active (CSV notes a 2026-12-18 release).

## Ideas worth taking

- **Start-up speed as a headline feature:** a scripting tool you can invoke
  like `sed` without paying interpreter start-up every time. adopt (PH05) as
  a standard to measure tam-clam against; reject the GraalVM route to it.
- **Single-binary, batteries-included scripting:** one file, no environment
  setup. consider (future) only as evidence users value this; Lua 5.5 already
  gives Tamlinux a fast scripting story without a second runtime in tam-clam.

## Things to avoid

- **Clojure/JVM/GraalVM runtime in tam-clam.** reject. No JVM in tam-clam.
- **Tasks/pods machinery in the shell.** reject (future); `make`-style task
  running is another tool's job.

## Where to look

- `https://github.com/babashka/babashka` — README states it does not replace shells.
