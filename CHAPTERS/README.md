# kENGINE Hacking — The Book

A hands-on course in reverse engineering. You take the first-person shooter you
built in [kENGINE](https://github.com/mytechnotalent/kENGINE) and read it the way
an analyst reads a program they did not write — except that here you did write it,
so every finding checks against your own source.

> **This is a defensive, educational course.** Every step is done to your own
> build, on throwaway copies, to learn how the program and its checks work and to
> make them stronger.

> **Everything is measured.** The game has a `--check` mode that plays itself the
> same way every time. The numbers in these chapters came from running it.

---

## Preambles

The ground: what reverse engineering is, how your C becomes arm64, what a macOS program file holds, and the tools you will use.

| # | Chapter | What you learn |
|---|---------|----------------|
| `00` | [Setup](chapter-00-setup.md) | Install the tools, build the kENGINE game from source, and run its deterministic self-check so you have a known program to study. |
| `01` | [What Reverse Engineering Is](chapter-01-what-is-reverse-engineering.md) | Understand what it means to read a program that has already been compiled, and why doing it to your own code is the honest way to learn. |
| `02` | [From C to arm64](chapter-02-from-c-to-arm64.md) | Watch one kENGINE function become arm64 instructions, and learn to read a prologue, a call and a return. |
| `03` | [The Mach-O File](chapter-03-the-mach-o-file.md) | Learn the parts of a macOS program file, the segments and sections, and read them with otool and nm. |
| `04` | [The Toolbox](chapter-04-the-toolbox.md) | Meet lldb, gdb, nm, otool, strings and Ghidra, each used on a kENGINE function you can name. |
| `05` | [Static and Dynamic](chapter-05-static-and-dynamic.md) | Learn the difference between reading code at rest and watching it run, and when each one answers the question faster. |
| `06` | [Symbols and strip](chapter-06-symbols-and-strip.md) | See what a name gives you in a program, and what the strip tool takes away, by building the game with and without symbols. |

---

## Static Reading

Read the program at rest in Ghidra, find its functions and its data tables, then do it again on a stripped build.

| # | Chapter | What you learn |
|---|---------|----------------|
| `07` | [Opening the Program in Ghidra](chapter-07-opening-in-ghidra.md) | Load the game into Ghidra, let it analyze, and find main and game_run. |
| `08` | [Reading the Simulation](chapter-08-reading-sim-tick.md) | Read sim_tick, the heart of the game, in the disassembler and match it to your own sim.c. |
| `09` | [Finding the Data Tables](chapter-09-finding-the-tables.md) | Find the WEAPONS, KINDS and SKILL_DAMAGE tables as bytes in the program and decode them back into the structs from defs.c. |
| `10` | [Records in the Program](chapter-10-records-in-memory.md) | Work out the field offsets of the player and enemy records from the instructions that read them. |
| `11` | [Strings as a Map](chapter-11-strings-as-a-map.md) | Use the text in the program to find the menu, HUD and save code without any symbols. |
| `12` | [Reading Without Symbols](chapter-12-reading-without-symbols.md) | Redo the earlier lessons on the stripped build and recover the same functions from structure alone. |

---

## Dynamic Analysis

Watch the program run under the debugger: breakpoints, memory, the random number generator, a shot, the enemies.

| # | Chapter | What you learn |
|---|---------|----------------|
| `13` | [Your First Breakpoint](chapter-13-first-breakpoint.md) | Stop the game inside player_hurt, read the arguments, and follow the call that lowers health. |
| `14` | [Watching Memory Change](chapter-14-watching-memory.md) | Find the player health in memory and watch it fall during the self-check run. |
| `15` | [The Random Number Generator](chapter-15-the-rng.md) | Read rng.c, predict the next value in the debugger, and prove the whole game is decided by one seed. |
| `16` | [Following a Shot](chapter-16-following-a-shot.md) | Break on the hitscan path and read the box a bullet hit. |
| `17` | [Mapping the Enemies](chapter-17-mapping-the-enemies.md) | Walk the array of live enemies in memory and read each one. |

---

## Modifying Your Own Build

Change a copy of the program, prove the change with the self-check, and map every change back to your source.

| # | Chapter | What you learn |
|---|---------|----------------|
| `18` | [Change a Constant](chapter-18-change-a-constant.md) | Raise a weapon damage value in a copy of the program and watch the self-check finish faster. |
| `19` | [Patch a Branch](chapter-19-patch-a-branch.md) | Turn one decision in player_hurt and see the self-check health line change. |
| `20` | [From the Binary Back to the Source](chapter-20-binary-to-source.md) | Map a change in the program back to the exact C line that produced it, so you can read a difference both ways. |
| `21` | [Why the Signature Matters](chapter-21-why-signing-matters.md) | See that an edited, unsigned arm64 program will not run, and that re-signing is what lets a study copy start. |

---

## File Formats

The save and demo files you designed: their bytes, their checksum, and the sanity rules that decide what the game will load.

| # | Chapter | What you learn |
|---|---------|----------------|
| `22` | [The Save File by Hand](chapter-22-the-save-by-hand.md) | Read the KENG header, the version, the chunk count and the five chunks of a real save you make. |
| `23` | [The Checksum](chapter-23-the-checksum.md) | Rebuild codec_crc in a small program and verify the checksum of a real save. |
| `24` | [Reading a Save](chapter-24-reading-a-save.md) | Decode one real save field by field into the player position, health, ammo and keys. |
| `25` | [Editing a Save](chapter-25-editing-a-save.md) | Change a value, fix the checksum, and watch the game accept the file. |
| `26` | [The Sanity Rules](chapter-26-the-sanity-rules.md) | Read sane.c and see why a save that is only checksum-correct can still be refused, by forging one that passes the checksum but fails a rule. |
| `27` | [Passing Every Rule](chapter-27-passing-every-rule.md) | Forge a save that passes every rule, and reason about what sanity checking can and cannot prove. |
| `28` | [Save Migration](chapter-28-save-migration.md) | Read migrate.c and see how a version-1 file becomes a version-2 file on load, and what a changed version field can and cannot do. |
| `29` | [The Demo Format](chapter-29-the-demo-format.md) | Read demo.c: the header, the recorded commands, and the end checksum that ties a demo to one outcome. |
| `30` | [Forging a Demo](chapter-30-forging-a-demo.md) | Change one recorded command and watch the end checksum refuse it, then reason about why replay integrity holds. |
| `31` | [Map Packs and Paths](chapter-31-map-packs-and-paths.md) | See how the game refuses a mod or pack that tries to escape its folder with a parent path, a symlink or a hard link. |

---

## Defense

macOS code signing and the hardened runtime on your own build, and a new sanity rule you write to close a gap.

| # | Chapter | What you learn |
|---|---------|----------------|
| `32` | [What Signing Protects](chapter-32-what-signing-protects.md) | Tamper with a signed copy and watch codesign catch it. |
| `33` | [Hardened Runtime](chapter-33-hardened-runtime.md) | Turn on the hardened runtime on a copy and see it block the debugger, and learn what that costs a developer. |
| `34` | [Writing a Better Check](chapter-34-writing-a-better-check.md) | Add one new sanity rule to your own sane.c that closes a gap you found, and test it. |
| `35` | [The Threat Model](chapter-35-threat-model.md) | Decide which of these defenses matter for a single-player game, and which are theater. |

---

## Final Challenge

A stripped build with three planted changes. Find them with the tools from this book.

| # | Chapter | What you learn |
|---|---------|----------------|
| `36` | [The Final Challenge](chapter-36-the-crackme.md) | Find three planted changes in a stripped build using only the tools from this book, and write up each one with its address, its instruction and its matching source line. |

---

## Appendices

Reference you will come back to.

| # | Appendix |
|---|----------|
| `A01` | [Every lldb Command This Course Uses](appendix-01-lldb-commands.md) |
| `A02` | [gdb for This Course](appendix-02-gdb-commands.md) |
| `A03` | [Ghidra for This Course](appendix-03-ghidra.md) |
| `A04` | [nm, otool and strings Reference](appendix-04-nm-otool-strings.md) |
| `A05` | [The arm64 Instructions You Will See](appendix-05-arm64-instructions.md) |
| `A06` | [The Mach-O Layout of the kENGINE Build](appendix-06-mach-o-layout.md) |
| `A07` | [The KENG Save Format](appendix-07-save-format.md) |
| `A08` | [The Demo Format](appendix-08-demo-format.md) |
| `A09` | [The Checksum and the Sanity Rules](appendix-09-checksum-and-rules.md) |
| `A10` | [Glossary](appendix-10-glossary.md) |
| `A11` | [Credits](appendix-11-credits.md) |

---

When you have finished, go on to [kDOOM Development](https://github.com/mytechnotalent/kDOOM-Development).
