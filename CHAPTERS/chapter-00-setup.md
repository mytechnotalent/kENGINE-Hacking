# Chapter 00 - Setup

> **Before you start:** the [kENGINE](https://github.com/mytechnotalent/kENGINE) course, or any program of your own you can build.
>
> **Goal:** Install the tools, build the kENGINE game from source, and run its deterministic self-check so you have a known program to study.
>
> **Files:** `target/`, `docs/FACTS.txt`

This book studies one program: the kENGINE game you built. Before you can read it,
you need a copy of it on your computer and the tools to look inside it. This chapter
gets both, and runs the one command the rest of the book measures against.

## What you need

- **macOS on Apple Silicon.** The kENGINE game is an `arm64` program, and the book
  reads `arm64` instructions. Everything is native; no virtual machine.
- **The Xcode command-line tools.** They bring `clang`, `lldb`, `nm`, `otool`,
  `strings` and `codesign`.
- **raylib**, which the game is built on.
- **Ghidra** and **gdb** for a few chapters. lldb is enough for most.

```sh
xcode-select --install
brew install raylib ghidra gdb
```

## Build the program you will study

The `target` folder holds the kENGINE game's source. One command builds it.

```sh
cd target
make
```

This writes `kengine`, a `Mach-O 64-bit executable arm64`. Check it:

```sh
file kengine
```

```text
kengine: Mach-O 64-bit executable arm64
```

## The number the book measures against

The game has a hidden mode, `--check`, that plays itself the same way every time.
A second player, a bot, walks the whole campaign with no randomness but the seed it
is given, so the result never changes. That is what makes this book possible: you
can measure a number, change one byte, and measure again.

```sh
./kengine --check
```

The last lines, on the machine where this book was made:

```text
campaign: 6 of 6 levels finished in 23826 steps
annex: 2 of 2 levels finished in 1944 steps
level 1, skill 1: 1728 steps, 8 kills, 100 health
check: ok
```

Your step counts should match these exactly, because the run is deterministic. If
they do not, you built from a different kENGINE version; that is fine, just use
*your* numbers as the baseline everywhere the book says "on the machine where this
book was made."

## A word about addresses

A compiled program keeps its functions at addresses, and those addresses depend on
the compiler and the machine. This book **never** asks you to memorize one. Every
address it prints is from one build and is marked as such. You will learn to find
things by **name**, by **string** and by **structure**, and those never change.

## Checkpoint

- `make` in `target` produces `kengine`, an `arm64` program.
- `./kengine --check` ends with `check: ok` and a campaign step count.
- You understand why the book's addresses will differ from yours, and why that does
  not matter.

---

Next: [Chapter 01 - What Reverse Engineering Is](chapter-01-what-is-reverse-engineering.md)
