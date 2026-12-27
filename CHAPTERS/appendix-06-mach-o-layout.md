# Appendix A06 - The Mach-O Layout of the kENGINE Build

> Part of [kENGINE Hacking](README.md). Reference — come back to it as you work.

A Mach-O file is split into **segments**, and each segment holds **sections**. A
segment is a large region the loader maps into memory with one set of permissions; a
section is a labelled piece inside it. The sizes below are from the build this book
was made on, so yours may differ, but the shape is the same.

## The segments

See them with `otool -l`:

```sh
otool -l kengine | grep -E 'segname|vmsize'
```

| Segment | vmsize (this build) | What it holds |
| --- | --- | --- |
| `__PAGEZERO` | 0x100000000 | A guard region with no access, so a null pointer crashes at once. |
| `__TEXT` | 0x0011c000 | The code and read-only data. |
| `__DATA_CONST` | 0x00004000 | Constant data that is fixed up once when the file loads. |
| `__DATA` | 0x006dc000 | Writable data, including the big zero-filled game state. |
| `__LINKEDIT` | 0x00050000 | The symbol table and the code signature. |

## The sections that matter

| Section | size (this build) | What it holds |
| --- | --- | --- |
| `__TEXT,__text` | 0x000eb668 | The instructions. |
| `__TEXT,__cstring` | 0x0001df8e | The C string literals. |
| `__TEXT,__const` | 0x00009c80 | Read-only constants, such as the local `SKILL_DAMAGE`. |
| `__DATA_CONST,__const` | 0x00002e10 | Const tables fixed at load, such as `WEAPONS` and `KINDS`. |
| `__DATA,__data` | 0x00000c88 | Writable data set to a starting value. |
| `__DATA,__bss` | 0x006cf8f8 | Writable data that starts as zero; the large `sim` state lives here. |

## The libraries

The game links raylib **statically**, so raylib is baked in and is not a dependency.
The only dependencies are **13** system libraries:

```sh
otool -L kengine | tail -n +2 | wc -l
```

```text
      13
```

A short list with no Homebrew library in it is a sign that raylib was built in.

---

[Back to the index](README.md)
