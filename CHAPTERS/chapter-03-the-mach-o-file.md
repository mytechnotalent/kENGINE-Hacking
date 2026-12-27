# Chapter 03 - The Mach-O File

> **Before you start:** [Chapter 02 - From C to arm64](chapter-02-from-c-to-arm64.md)
>
> **Goal:** Learn the parts of a macOS program file, the segments and sections, and read them with otool and nm.
>
> **Files:** `target/kengine`, `target/src/`

A macOS program is not one flat blob of code. It is a **Mach-O** file, and inside it
the pieces are sorted into named rooms. Knowing the rooms tells you where to look: code
in one place, text in another, numbers that never change in a third. This chapter walks
the rooms of your kENGINE build and reads their real sizes.

## Segments and sections

A Mach-O file is split into **segments**, and each segment holds **sections**.

- A **segment** is a big region the operating system maps into memory with one set of
  permissions. kENGINE has four that matter: `__PAGEZERO` (a dead zone at address 0 that
  catches null-pointer bugs), `__TEXT` (code and read-only data, which the program may
  read and run but not change), `__DATA_CONST` (data fixed once the program starts), and
  `__DATA` (data the program writes while it runs).
- A **section** is a smaller named shelf inside a segment. The code lives in a section
  called `__text` inside the `__TEXT` segment. Text strings live in `__cstring`. And so
  on.

The tool that prints this map is `otool`. `otool -l` lists the **load commands** — the
file's own table of contents, including every segment and section.

## The rooms, with real sizes

Each section header has a `size` field. Pull the code section out by name:

```sh
otool -l target/kengine | grep -A4 'sectname __text'
```

```text
  sectname __text
   segname __TEXT
      addr 0x0000000100000fb0
      size 0x00000000000eb668
    offset 4016
```

The same command with a different section name reads any other room. On the machine
where this book was made, the rooms you will care about measure:

| section | segment | size (hex bytes) | what it holds |
| --- | --- | --- | --- |
| `__text` | `__TEXT` | `0x000eb668` | the machine code — every function |
| `__cstring` | `__TEXT` | `0x0001df8e` | C text strings, like "This save is damaged" |
| `__const` | `__TEXT` | `0x00009c80` | read-only constants built into the code |
| `__const` | `__DATA_CONST` | `0x00002e10` | constants fixed at startup (where `WEAPONS` lives) |
| `__data` | `__DATA` | `0x00000c88` | values the program changes as it runs |
| `__bss` | `__DATA` | `0x006cf8f8` | zero-filled room reserved for big globals |

Two things are worth a pause. There are **two** `__const` sections, one per segment —
the compiler keeps truly read-only numbers apart from ones that are set up once at
launch. And `__bss` is enormous (`0x006cf8f8`, about 7 MB) yet costs almost nothing on
disk: it is not stored byte for byte, it is only a *promise* to hand the program that
much zeroed memory. The game's big world and entity arrays live there.

(These sizes are from one build; the shape stays the same on yours, the exact numbers
may not.)

## Names, strings, and libraries

Three more quick readings round out the picture of the file.

`nm` lists the symbols — the names. The whole table is larger than the code section's
share of it:

```sh
nm target/kengine | wc -l
```

```text
5600
```

Of those, 3515 are **text symbols** (names of code); the rest name data and name the
functions the program borrows from the system. Chapter 06 is about that difference.

`otool -L` lists the libraries the program loads at launch — its **dynamic
dependencies**:

```sh
otool -L target/kengine | tail -n +2 | wc -l
```

```text
13
```

Thirteen, and every one is a system framework that ships with macOS (OpenGL, Cocoa,
IOKit, and so on). Notice what is **not** there: raylib, the game library kENGINE is
built on, was linked in **statically** — baked straight into `__text` — so it needs no
outside file at runtime. That is why the code section is as large as it is.

## Checkpoint

- You can name the four segments in kENGINE and say what each one is allowed to do.
- You can read the `size` field of any section with `otool -l`, and explain why `__bss`
  is huge on paper but tiny on disk.
- You can count the program's symbols with `nm` and its loaded libraries with
  `otool -L`, and say why raylib is not in that list.

---

Back: [Chapter 02 - From C to arm64](chapter-02-from-c-to-arm64.md)  
Next: [Chapter 04 - The Toolbox](chapter-04-the-toolbox.md)
