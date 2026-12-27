# Chapter 07 - Opening the Program in Ghidra

> **Before you start:** [Chapter 06 - Symbols and strip](chapter-06-symbols-and-strip.md)
>
> **Goal:** Load the game into Ghidra, let it analyze, and find main and game_run.
>
> **Files:** `target/kengine`, `target/src/game.c`

A disassembler turns a program back into instructions you can read, and names the
pieces it can. Ghidra is a free one, and it has a decompiler that shows a C-like
version of each function next to the raw instructions. This chapter loads your
kENGINE build into Ghidra, lets it study the program, and finds two functions by
name: `main`, where the program starts, and `game_run`, the main loop.

## Start Ghidra and make a project

Ghidra is a Java program. Start it from the folder you unpacked:

```sh
/Applications/ghidra_12.0.4_PUBLIC/ghidraRun
```

The first window is the project manager. A **project** is a folder where Ghidra
keeps what it learns about your programs. Make one:

- Choose **File > New Project**.
- Pick **Non-Shared Project** and click **Next**.
- Give it a name, such as `kengine`, pick where to save it, and click **Finish**.

## Import the program

Now bring the game in:

- Choose **File > Import File**.
- Point it at your build, `target/kengine`, and click **Select File To Import**.

Ghidra reads the Mach-O header you met in Chapter 03 and fills in the format and
language for you. It shows something like **Format: Mac OS X Mach-O** and a
**Language** that starts with **AARCH64** — that is `arm64`. Click **OK**, then
**OK** again on the summary.

## Let it analyze

Double-click the new `kengine` entry in the project tree. It opens in the
**CodeBrowser**, Ghidra's main window. A box asks:

```text
kengine has not been analyzed. Would you like to analyze it now?
```

Click **Yes**. The next box lists the **analyzers** — the steps Ghidra runs to find
functions, follow calls, and recover strings. The defaults are good for this
program, so click **Analyze**.

Analysis takes a little while. Watch the bottom-right corner: a progress bar runs
while it works, and the status line goes quiet when it is done. Because the program
still has its symbols (Chapter 06), Ghidra keeps the real function names instead of
making up its own.

## Find main and game_run

On the left is the **Symbol Tree**. Open the **Functions** folder and you see a long
list of names. You do not scroll it by hand. Use the filter box at the bottom of the
Symbol Tree:

- Type `main` in the filter. The list shrinks to names that contain "main". Click
  **main** and the listing jumps to it.
- Clear the box and type `game_run`. Click **game_run** to jump to it.

When you click a function, three things move together: the **Listing** in the middle
shows its instructions, the **Decompiler** on the right shows a C-like version, and
the address field at the top shows where it lives. The decompiler view of
`game_run` reads like a loop that reads input, advances the game, and draws a frame
over and over — the shape of a game's main loop.

## Confirm the names are really there

You do not have to trust the tool. The `nm` command lists a program's named symbols
(Chapter 06), and you can ask it for these two by name:

```sh
nm target/kengine | grep -E ' T _(main|game_run)'
```

On the machine where this book was made:

```text
00000001000057fc T _game_run
00000001000081a4 T _main
```

The `T` means the symbol is a function in the program's text (its code). The leading
`_` is the underscore macOS adds to C names. Your addresses will differ, because
they depend on the build and the machine — that is why you find these functions by
**name** in the Symbol Tree, never by typing an address. The names are what stay the
same.

## Checkpoint

- You made a Ghidra project, imported `target/kengine`, and ran auto-analysis.
- You used the Symbol Tree filter to jump to `main` and `game_run` by name.
- You confirmed both names exist with `nm ... | grep`, and you can say why the
  addresses it prints are not worth memorizing.

---

Back: [Chapter 06 - Symbols and strip](chapter-06-symbols-and-strip.md)  
Next: [Chapter 08 - Reading the Simulation](chapter-08-reading-sim-tick.md)
