# Appendix A02 - gdb for This Course

> Part of [kENGINE Hacking](README.md). Reference — come back to it as you work.

gdb can do everything lldb does, with different words. On macOS lldb is already
installed and already works on a signed copy, so **this book uses lldb by default**.
Use this page when you prefer gdb or follow notes written for it. On macOS gdb also
needs a signed copy, and it often needs extra setup (codesigning gdb itself with a
special permission) before it can attach.

| gdb | lldb (book default) | What it does |
| --- | --- | --- |
| `break NAME` | `breakpoint set --name NAME` | Stop at the function `NAME`. |
| `run [args]` | `run [args]` | Start the program (for this book, `run --check`). |
| `info registers [REG]` | `register read [REG]` | Print the registers. |
| `x/FMT ADDR` | `memory read ADDR` | Examine memory at an address. |
| `bt` | `bt` | Backtrace: the chain of calls that led here. |
| `disassemble NAME` | `disassemble --name NAME` | Show a function's instructions. |
| `continue` | `continue` | Resume until the next breakpoint. |

The ideas are the same in both tools: stop by name, read registers, read the stack,
read the instructions, resume. Learn one and the other is a short step away.

---

[Back to the index](README.md)
