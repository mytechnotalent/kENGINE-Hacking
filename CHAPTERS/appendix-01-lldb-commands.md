# Appendix A01 - Every lldb Command This Course Uses

> Part of [kENGINE Hacking](README.md). Reference — come back to it as you work.

The debugger stops the game at a line you choose and lets you read its registers and
memory. lldb ships with the Xcode command-line tools, so it is the debugger this
book uses by default. macOS will not attach to a program that is not signed, so work
on a signed study copy first:

```sh
cp kengine study
codesign -f -s - study
lldb ./study
```

Every command below is typed at the `(lldb)` prompt.

| Command | What it does |
| --- | --- |
| `breakpoint set --name NAME` | Stop the program when it reaches the function `NAME`. Short form: `b NAME`. |
| `run [args]` | Start the program, passing any arguments (for this book, `run --check`). |
| `register read REG [REG ...]` | Print one or more registers, such as `register read x0 s0`. |
| `memory read ADDR` | Show the bytes at an address, such as `memory read \$x0`. Short form: `x`. |
| `bt [N]` | Backtrace: print the chain of calls that led to this spot (at most `N` frames). |
| `disassemble --name NAME` | Show the instructions of the function `NAME`. |
| `continue` | Run until the next breakpoint. Short form: `c`. |
| `kill` | Stop the running program but stay inside lldb. |
| `quit` | Leave lldb. |

A breakpoint set by **name** needs no address, so it works on any build. That is why
the book sets breakpoints by name and never by number.

---

[Back to the index](README.md)
