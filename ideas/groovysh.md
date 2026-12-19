# groovysh

*Starter notes from CSV survey 2026-12-19. Check against source before acting.*

## What it is

- **BOUNDARY — not a shell.** A JVM REPL for Groovy with its own slash
  commands (`/cat`, `/ls`, `/cd`, `/slurp`, `/!cmd` shell escape), shared
  variables, and aliases. **Language:** Groovy/Java. **License:** not verified (partial).
- **Platform/status:** JVM/Linux; active Groovy 6 docs (CSV). Principal partial in CSV.

## Ideas worth taking

- **`/slurp` — read a whole file into a variable in one command.** consider
  (future) for a Lua face (Lua's `io` already does this; the lesson is that
  file-to-value belongs in the language mode, not as shell syntax).
- **Shell escape (`/!cmd`) and shared variables across evals:** same modal
  lesson as IPython/Julia — one explicit prefix. consider (future) only.
- **Language cwd vs shell cwd can differ — and that confuses people** (CSV
  relevance note). reject (future): if we ever add a mode, document cwd
  ownership in the prompt/help, or do not add the mode.

## Things to avoid

- **JVM/Groovy runtime in tam-clam.** reject; no JVM.
- **Slash-command sprawl as a substitute for a language's own verbs.**
  reject (future); keep any mode's command set tiny and documented (`help`, PH04 done).

## Where to look

- `https://docs.groovy-lang.org/latest/html/documentation/groovysh.html` (CSV URL; docs, not a repo clone URL).
