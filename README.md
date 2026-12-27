![image](https://github.com/mytechnotalent/kENGINE-Hacking/blob/main/kENGINE-Hacking.png?raw=true)

## FREE Reverse Engineering Self-Study Course [HERE](https://github.com/mytechnotalent/Reverse-Engineering)

<br>

# kENGINE Hacking

A FREE comprehensive step-by-step course on reverse engineering a real game: the first-person dungeon shooter you built in [kENGINE](https://github.com/mytechnotalent/kENGINE). You wrote every line of this program, so every finding can be checked against your own source. That makes it the honest way to learn reverse engineering: you never have to guess whether an answer is right.

You read the compiled program with a disassembler and a debugger, find the game in memory, study the save and demo file formats you designed, and see why the game's own integrity checks accept some files and refuse others.

> **This is a defensive course.** Everything is done to your own build, on throwaway copies, to understand how the program and its checks work and to make those checks stronger. The only target is your own software; there is no attack on anyone else's program, no shareable cheat, and no defeating of another program's protection. It is meant for a university reverse-engineering class.

<br>

# FREE Book [Read Online](https://github.com/mytechnotalent/kENGINE-Hacking/blob/main/CHAPTERS/README.md)

<br>

# Required Skills

Students must have a working understanding of the following items:

- **The kENGINE course**, or a program of your own that you can build. You reverse the game you already wrote, so the source is your answer key.

- **C Programming:** variables, control flow, functions, pointers, structs and arrays. All taught in [kENGINE](https://github.com/mytechnotalent/kENGINE).

- **Binary and Hexadecimal:** bits, bytes and two's complement.

- **Command Line Interface (CLI):** navigating directories and running make and gcc.

  - Training Link [HERE](https://www.freecodecamp.org/news/command-line-commands-cli-tutorial)

<br>

# Development Environment Setup

Everything installs natively. No VM is required. The book is written and tested on macOS with Apple Silicon, where the kENGINE game is an `arm64` program.

```sh
xcode-select --install
brew install raylib ghidra gdb
git lfs install
```

- **lldb** ships with the Xcode command-line tools.
- **gdb** and **Ghidra** are used from a few chapters; lldb is enough for most.

Full setup, and how to build the target you will study, is in [Chapter 00 - Setup](https://github.com/mytechnotalent/kENGINE-Hacking/blob/main/CHAPTERS/chapter-00-setup.md).

<br>

# References

This repository includes the references needed for the course:

- **The KENG save format** (see CHAPTERS/appendix-07-save-format.md)

- **The demo format** (see CHAPTERS/appendix-08-demo-format.md)

- **The checksum and the sanity rules** (see CHAPTERS/appendix-09-checksum-and-rules.md)

- **arm64 instructions, Mach-O layout, and the lldb, gdb, nm, otool and strings references** (see the appendices)

The book's reference appendices live in [CHAPTERS/](https://github.com/mytechnotalent/kENGINE-Hacking/blob/main/CHAPTERS/README.md).

<br>

# Syllabus

## Preambles

- **Chapter 00 - Setup** -> Click [HERE](https://github.com/mytechnotalent/kENGINE-Hacking/blob/main/CHAPTERS/chapter-00-setup.md) to read.
- **Chapter 01 - What Reverse Engineering Is** -> Click [HERE](https://github.com/mytechnotalent/kENGINE-Hacking/blob/main/CHAPTERS/chapter-01-what-is-reverse-engineering.md) to read.
- **Chapter 02 - From C to arm64** -> Click [HERE](https://github.com/mytechnotalent/kENGINE-Hacking/blob/main/CHAPTERS/chapter-02-from-c-to-arm64.md) to read.
- **Chapter 03 - The Mach-O File** -> Click [HERE](https://github.com/mytechnotalent/kENGINE-Hacking/blob/main/CHAPTERS/chapter-03-the-mach-o-file.md) to read.
- **Chapter 04 - The Toolbox** -> Click [HERE](https://github.com/mytechnotalent/kENGINE-Hacking/blob/main/CHAPTERS/chapter-04-the-toolbox.md) to read.
- **Chapter 05 - Static and Dynamic** -> Click [HERE](https://github.com/mytechnotalent/kENGINE-Hacking/blob/main/CHAPTERS/chapter-05-static-and-dynamic.md) to read.
- **Chapter 06 - Symbols and strip** -> Click [HERE](https://github.com/mytechnotalent/kENGINE-Hacking/blob/main/CHAPTERS/chapter-06-symbols-and-strip.md) to read.


## Static Reading

- **Chapter 07 - Opening the Program in Ghidra** -> Click [HERE](https://github.com/mytechnotalent/kENGINE-Hacking/blob/main/CHAPTERS/chapter-07-opening-in-ghidra.md) to read.
- **Chapter 08 - Reading the Simulation** -> Click [HERE](https://github.com/mytechnotalent/kENGINE-Hacking/blob/main/CHAPTERS/chapter-08-reading-sim-tick.md) to read.
- **Chapter 09 - Finding the Data Tables** -> Click [HERE](https://github.com/mytechnotalent/kENGINE-Hacking/blob/main/CHAPTERS/chapter-09-finding-the-tables.md) to read.
- **Chapter 10 - Records in the Program** -> Click [HERE](https://github.com/mytechnotalent/kENGINE-Hacking/blob/main/CHAPTERS/chapter-10-records-in-memory.md) to read.
- **Chapter 11 - Strings as a Map** -> Click [HERE](https://github.com/mytechnotalent/kENGINE-Hacking/blob/main/CHAPTERS/chapter-11-strings-as-a-map.md) to read.
- **Chapter 12 - Reading Without Symbols** -> Click [HERE](https://github.com/mytechnotalent/kENGINE-Hacking/blob/main/CHAPTERS/chapter-12-reading-without-symbols.md) to read.


## Dynamic Analysis

- **Chapter 13 - Your First Breakpoint** -> Click [HERE](https://github.com/mytechnotalent/kENGINE-Hacking/blob/main/CHAPTERS/chapter-13-first-breakpoint.md) to read.
- **Chapter 14 - Watching Memory Change** -> Click [HERE](https://github.com/mytechnotalent/kENGINE-Hacking/blob/main/CHAPTERS/chapter-14-watching-memory.md) to read.
- **Chapter 15 - The Random Number Generator** -> Click [HERE](https://github.com/mytechnotalent/kENGINE-Hacking/blob/main/CHAPTERS/chapter-15-the-rng.md) to read.
- **Chapter 16 - Following a Shot** -> Click [HERE](https://github.com/mytechnotalent/kENGINE-Hacking/blob/main/CHAPTERS/chapter-16-following-a-shot.md) to read.
- **Chapter 17 - Mapping the Enemies** -> Click [HERE](https://github.com/mytechnotalent/kENGINE-Hacking/blob/main/CHAPTERS/chapter-17-mapping-the-enemies.md) to read.


## Modifying Your Own Build

- **Chapter 18 - Change a Constant** -> Click [HERE](https://github.com/mytechnotalent/kENGINE-Hacking/blob/main/CHAPTERS/chapter-18-change-a-constant.md) to read.
- **Chapter 19 - Patch a Branch** -> Click [HERE](https://github.com/mytechnotalent/kENGINE-Hacking/blob/main/CHAPTERS/chapter-19-patch-a-branch.md) to read.
- **Chapter 20 - From the Binary Back to the Source** -> Click [HERE](https://github.com/mytechnotalent/kENGINE-Hacking/blob/main/CHAPTERS/chapter-20-binary-to-source.md) to read.
- **Chapter 21 - Why the Signature Matters** -> Click [HERE](https://github.com/mytechnotalent/kENGINE-Hacking/blob/main/CHAPTERS/chapter-21-why-signing-matters.md) to read.


## File Formats

- **Chapter 22 - The Save File by Hand** -> Click [HERE](https://github.com/mytechnotalent/kENGINE-Hacking/blob/main/CHAPTERS/chapter-22-the-save-by-hand.md) to read.
- **Chapter 23 - The Checksum** -> Click [HERE](https://github.com/mytechnotalent/kENGINE-Hacking/blob/main/CHAPTERS/chapter-23-the-checksum.md) to read.
- **Chapter 24 - Reading a Save** -> Click [HERE](https://github.com/mytechnotalent/kENGINE-Hacking/blob/main/CHAPTERS/chapter-24-reading-a-save.md) to read.
- **Chapter 25 - Editing a Save** -> Click [HERE](https://github.com/mytechnotalent/kENGINE-Hacking/blob/main/CHAPTERS/chapter-25-editing-a-save.md) to read.
- **Chapter 26 - The Sanity Rules** -> Click [HERE](https://github.com/mytechnotalent/kENGINE-Hacking/blob/main/CHAPTERS/chapter-26-the-sanity-rules.md) to read.
- **Chapter 27 - Passing Every Rule** -> Click [HERE](https://github.com/mytechnotalent/kENGINE-Hacking/blob/main/CHAPTERS/chapter-27-passing-every-rule.md) to read.
- **Chapter 28 - Save Migration** -> Click [HERE](https://github.com/mytechnotalent/kENGINE-Hacking/blob/main/CHAPTERS/chapter-28-save-migration.md) to read.
- **Chapter 29 - The Demo Format** -> Click [HERE](https://github.com/mytechnotalent/kENGINE-Hacking/blob/main/CHAPTERS/chapter-29-the-demo-format.md) to read.
- **Chapter 30 - Forging a Demo** -> Click [HERE](https://github.com/mytechnotalent/kENGINE-Hacking/blob/main/CHAPTERS/chapter-30-forging-a-demo.md) to read.
- **Chapter 31 - Map Packs and Paths** -> Click [HERE](https://github.com/mytechnotalent/kENGINE-Hacking/blob/main/CHAPTERS/chapter-31-map-packs-and-paths.md) to read.


## Defense

- **Chapter 32 - What Signing Protects** -> Click [HERE](https://github.com/mytechnotalent/kENGINE-Hacking/blob/main/CHAPTERS/chapter-32-what-signing-protects.md) to read.
- **Chapter 33 - Hardened Runtime** -> Click [HERE](https://github.com/mytechnotalent/kENGINE-Hacking/blob/main/CHAPTERS/chapter-33-hardened-runtime.md) to read.
- **Chapter 34 - Writing a Better Check** -> Click [HERE](https://github.com/mytechnotalent/kENGINE-Hacking/blob/main/CHAPTERS/chapter-34-writing-a-better-check.md) to read.
- **Chapter 35 - The Threat Model** -> Click [HERE](https://github.com/mytechnotalent/kENGINE-Hacking/blob/main/CHAPTERS/chapter-35-threat-model.md) to read.


## Final Challenge

- **Chapter 36 - The Final Challenge** -> Click [HERE](https://github.com/mytechnotalent/kENGINE-Hacking/blob/main/CHAPTERS/chapter-36-the-crackme.md) to read.


## Appendices

- **Appendix A01 - Every lldb Command This Course Uses** -> Click [HERE](https://github.com/mytechnotalent/kENGINE-Hacking/blob/main/CHAPTERS/appendix-01-lldb-commands.md) to read.
- **Appendix A02 - gdb for This Course** -> Click [HERE](https://github.com/mytechnotalent/kENGINE-Hacking/blob/main/CHAPTERS/appendix-02-gdb-commands.md) to read.
- **Appendix A03 - Ghidra for This Course** -> Click [HERE](https://github.com/mytechnotalent/kENGINE-Hacking/blob/main/CHAPTERS/appendix-03-ghidra.md) to read.
- **Appendix A04 - nm, otool and strings Reference** -> Click [HERE](https://github.com/mytechnotalent/kENGINE-Hacking/blob/main/CHAPTERS/appendix-04-nm-otool-strings.md) to read.
- **Appendix A05 - The arm64 Instructions You Will See** -> Click [HERE](https://github.com/mytechnotalent/kENGINE-Hacking/blob/main/CHAPTERS/appendix-05-arm64-instructions.md) to read.
- **Appendix A06 - The Mach-O Layout of the kENGINE Build** -> Click [HERE](https://github.com/mytechnotalent/kENGINE-Hacking/blob/main/CHAPTERS/appendix-06-mach-o-layout.md) to read.
- **Appendix A07 - The KENG Save Format** -> Click [HERE](https://github.com/mytechnotalent/kENGINE-Hacking/blob/main/CHAPTERS/appendix-07-save-format.md) to read.
- **Appendix A08 - The Demo Format** -> Click [HERE](https://github.com/mytechnotalent/kENGINE-Hacking/blob/main/CHAPTERS/appendix-08-demo-format.md) to read.
- **Appendix A09 - The Checksum and the Sanity Rules** -> Click [HERE](https://github.com/mytechnotalent/kENGINE-Hacking/blob/main/CHAPTERS/appendix-09-checksum-and-rules.md) to read.
- **Appendix A10 - Glossary** -> Click [HERE](https://github.com/mytechnotalent/kENGINE-Hacking/blob/main/CHAPTERS/appendix-10-glossary.md) to read.
- **Appendix A11 - Credits** -> Click [HERE](https://github.com/mytechnotalent/kENGINE-Hacking/blob/main/CHAPTERS/appendix-11-credits.md) to read.

<br>

# Credits

The kENGINE game this course studies, this reverse-engineering course and this book are by Kevin Thomas.

<br>

# License

[MIT](https://github.com/mytechnotalent/kENGINE-Hacking/blob/main/LICENSE)
