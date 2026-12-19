# fzf (shell integration)
*Source basis: CSV survey 2026-12-19, checked against primary repo 2026-12-19.*

## What it is

Go plus shell scripts, MIT (junegunn/fzf; CSV: Verified, v0.76.0 reported). Not a shell; a tool that wraps or extends a shell — a general-purpose fuzzy finder/picker binary with shell integration: `Ctrl+R` history, `Ctrl+T` files, `Alt+C` dirs, `**` completion trigger, preview panes, multi-select. The shell integration is small key-binding scripts feeding lists to the binary.

## Ideas worth taking

- **One picker protocol for history/files/dirs** with preview — **consider (future)**: the *protocol* (feed lines, get selection back into the line) fits tam-clam's own menu (PH04); the binary does not. Mnemonic keys (Fred's rule) replace `Ctrl+T/Ctrl+R` defaults.
- **Fuzzy subsequence matching + ranking** — **consider (PH05)** for tam-clam's completion/history-search ranking: deterministic, explainable scoring, no model file.
- **Preview pane** — **consider (future)** for file completion: show type/size/target without leaving the editor; bounded, synchronous.
- **History search as a picker, command lands editable in the line** — **done in part (PH03, 0.2.1)**: Ctrl+F prefix search; picker UI is the remaining idea.

## Things to avoid

- **Go binary + external process per picker invocation as a tam-clam dependency** — fork/exec, extra runtime, sandbox/path issues. reject as component.
- **Shell-integration scripts that rewrite the line from outside** — breaks tam-clam's in-process editor model. reject; build picker inside `src/edit/`.
- **Programmable event-driven TUI surface** — scope far beyond a shell's editor. reject.

## Where to look

- https://github.com/junegunn/fzf — README, `shell/` integration scripts, man page `fzf(1)`. Use as protocol reference only.
