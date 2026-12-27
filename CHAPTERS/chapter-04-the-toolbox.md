# Chapter 04 - The Toolbox

> **Before you start:** [Chapter 03 - The Mach-O File](chapter-03-the-mach-o-file.md)
>
> **Goal:** Meet lldb, gdb, nm, otool, strings and Ghidra, each used on a kENGINE function you can name.
>
> **Files:** `target/kengine`, `lldb/`, `tools/`

A reverser keeps a small set of tools and knows one move in each. This chapter runs
each tool once, all on the same target — the `player_hurt` function — so you can feel
what each one is for. You met `player_hurt` in Chapter 02; here it is the thing every
tool points at.

## nm — find it by name

`nm` lists the program's symbols and their addresses. Pipe it through `grep` to find
one:

```sh
nm target/kengine | grep player_hurt
```

```text
000000010000a56c T _player_hurt
```

The `T` means this is a text symbol — a function with real code behind it. The address
`0x10000a56c` is where it sits **on this build**; yours will differ, and that is fine.
The name will not. (macOS puts an underscore in front of C names, so `player_hurt`
shows as `_player_hurt`.)

## strings — read the text baked in

`strings` prints runs of readable text found in the file. It is how you find messages,
format strings, and file markers. Try to find the save file's magic word, `KENG`:

```sh
strings target/kengine | grep KENG
```

```text
```

Nothing. That is a real and useful lesson: not every string in your C survives into the
program. The save code builds `KENG` by packing four letters into one number at compile
time, so the letters never sit in the file as text for `strings` to find. The chunk
**names** inside a save are stored as a plain table, though, so those do show up:

```sh
strings target/kengine | grep -E '^(PLYR|WRLD|SECT|ENTS|STAT)$'
```

```text
PLYR
WRLD
SECT
ENTS
STAT
```

Those five are the save chunks you will take apart in Part 3. `strings` found the ones
stored as text and missed the one the compiler turned into a number.

## otool — look at the file's structure

`otool` reads the Mach-O structure. One quick use is listing the libraries the program
loads:

```sh
otool -L target/kengine | tail -n +2 | wc -l
```

```text
13
```

Thirteen system libraries, and no raylib — it was linked in statically (Chapter 03).
`otool` also disassembles and prints section sizes; you will lean on it throughout.

## lldb — watch it, and read its code

`lldb` is the debugger. It can run the program and stop it (Chapter 13), but it can also
read the code at rest. First make a signed study copy (macOS needs a signature, and an
ad-hoc one — a seal with no name — is enough):

```sh
cd target
cp kengine study
codesign -f -s - study
```

Now disassemble `player_hurt` **by name**, no address needed:

```sh
lldb -b -o 'disassemble --name player_hurt' ./study
```

lldb prints each instruction with its live address and an offset like `<+0>`. Trimmed to
the offsets and the lines that matter, it reads:

```text
study`player_hurt:
<+0>:   stp    x22, x21, [sp, #-0x30]!
...
<+32>:  ldrsw  x8, [x20, #0xf54]          ; load s->skill
<+40>:  add    x9, x9, #0xf40             ; SKILL_DAMAGE
<+44>:  ldr    s1, [x9, x8, lsl #2]       ; SKILL_DAMAGE[skill]
<+48>:  fmul   s0, s0, s1                 ; damage * SKILL_DAMAGE[skill]
<+56>:  bl     health_damage
<+64>:  orr    w8, w8, #0x10              ; s->events |= EV_HURT
...
<+104>: ret
```

Same function, same shapes as Chapter 02. Reading code this way needs no running
process, so it works even on a headless machine.

## gdb and Ghidra — the other two

Two more tools round out the kit:

- **gdb** is a second debugger, much like lldb. On macOS it also needs a signature to
  attach. If you already know gdb from another system, you can use it here; this book
  uses lldb because it ships with the Xcode tools.
- **Ghidra** is a free **decompiler**. It reads the whole program and turns the arm64
  instructions back into C-like code you can click through. It is the tool for reading a
  big function without running it, and Chapter 07 opens kENGINE in it.

## Checkpoint

- You found `player_hurt` by name with `nm` and read its address and `T` type.
- You saw why `strings | grep KENG` finds nothing, and found the save chunk names that
  *are* stored as text.
- You signed a study copy and disassembled `player_hurt` by name in lldb, and you can
  say in one line what gdb and Ghidra each add.

---

Back: [Chapter 03 - The Mach-O File](chapter-03-the-mach-o-file.md)  
Next: [Chapter 05 - Static and Dynamic](chapter-05-static-and-dynamic.md)
