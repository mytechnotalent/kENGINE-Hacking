# Appendix A10 - Glossary

> Part of [kENGINE Hacking](README.md). Reference — come back to it as you work.

Every term the book introduces, in one sentence each.

| Term | Meaning |
| --- | --- |
| reverse engineering | Studying a finished program to learn how it works, without its original notes. |
| disassembler | A tool that turns a program's raw bytes back into readable instructions. |
| decompiler | A tool that turns instructions back into something close to the original C. |
| debugger | A tool that stops a running program so you can read its registers and memory. |
| breakpoint | A spot you mark so the debugger stops the program when it gets there. |
| register | A tiny, very fast storage slot inside the processor; arguments and results live here. |
| stack | The scratch area a function uses for its own data and its return address. |
| symbol | A name the compiler keeps for a function or a piece of data, with its address. |
| strip | To remove the symbols from a program, leaving the code but hiding the names. |
| Mach-O | The file format macOS uses for programs and libraries. |
| segment | A large region of a Mach-O file the loader maps with one set of permissions. |
| section | A labelled piece inside a segment, such as the code or the string literals. |
| arm64 | The instruction set of Apple Silicon processors; also called AArch64. |
| prologue | The first instructions of a function, which save registers and set up the frame. |
| epilogue | The last instructions of a function, which restore registers and return. |
| little-endian | Storing a number with its lowest byte first, the way arm64 and this file format do. |
| checksum | A short number computed from a file, used to notice if the file changed. |
| CRC-32 | A 32-bit checksum built by folding in a polynomial; this game uses `0xEDB88320`. |
| sanity rule | A check that a value could really have come from playing, not only that the file is whole. |
| ad-hoc signature | A code signature with no developer name; enough to let macOS run and debug a copy. |
| hardened runtime | A signing option that, among other things, refuses to let a debugger attach. |
| patch | A change made to a program's bytes, in the book always on a throwaway study copy. |
| LCG | A linear congruential generator: the simple formula this game's randomness uses. |
| deterministic | Giving the exact same result every run, which is what `--check` does. |

---

[Back to the index](README.md)
