# Chapter 11 - Strings as a Map

> **Before you start:** [Chapter 10 - Records in the Program](chapter-10-records-in-memory.md)
>
> **Goal:** Use the text in the program to find the menu, HUD and save code without any symbols.
>
> **Files:** `target/src/`

A program is full of text: menu labels, messages on the screen, the names of save
chunks, the warning it prints when a save is bad. That text is a map. Each string
sits at an address, and the code that shows it has to load that address, so a string
leads you straight to the code that uses it. This chapter reads the strings out of
your kENGINE build and follows one to the code behind it.

## List the strings

The `strings` tool prints the runs of readable text in a file. The `-t x` option
prints each one's **offset** in the file, in hex, so you know where it lives:

```sh
strings -t x target/kengine | grep -iE 'save|kENGINE'
```

On the machine where this book was made, among the lines you see:

```text
ef657  kENGINE
ef6d2  kENGINE 1.2.0
ef748  Saved
ef74e  Not saved!
f0316  This save is from a newer game
f0335  This save is damaged
f034a  The map of this save was changed
f036b  The level of this save is missing
f038d  This save cannot come from the game
f062d  Save game
```

Right away the strings sketch the save system: there is a "Save game" menu item, a
"Saved" / "Not saved!" result, and a row of refusal messages. Two of those —
"This save is damaged" and "This save cannot come from the game" — are the exact
two gates you will meet in Chapters 23 and 26. You found the shape of the save
loader before reading a single instruction.

## From an offset to an address

`strings` printed a **file offset**. The disassembler works in **addresses**. For
this program the two differ by a fixed amount. The text segment loads at address
`0x100000000` and starts at file offset `0`:

```sh
otool -l target/kengine | grep -A2 'segname __TEXT'
```

```text
   vmaddr 0x0000000100000000
   fileoff 0
```

So a string's address is its file offset plus `0x100000000`. The string at file
offset `0xf038d` is at address `0x1000f038d` on this build. Your numbers will
differ; the method of adding the segment's base is what carries over.

## Follow a string to its code in Ghidra

A string by itself is only a clue. The payoff is finding **who uses it**. Ghidra
makes that one step:

- Open **Window > Defined Strings**. This lists every string Ghidra found, with its
  address.
- Type part of the text, such as `cannot come`, in the filter. Click the row for
  "This save cannot come from the game" to jump to its address in the Listing.
- With the string selected, press **Ctrl+Shift+F**, or right-click and choose
  **References > Show References to Address**. A small window lists every place in
  the code that loads this string's address.
- Double-click a reference. Ghidra jumps to the instruction — an `adrp` plus `add`
  that builds the string's address — and the Decompiler on the right shows the
  function around it.

The reference lands you in the save-loading code. You can check your work against
the source: that message comes from `savegame.c`, where the loader picks the reason
a save was turned away:

```c
: "This save cannot come from the game";
```

A string you can read led you to the function that decides whether a save is
allowed — without knowing its name in advance.

## When the text is not a string

Not every meaningful word shows up in `strings`. The save file begins with the four
letters `KENG`, its magic marker, yet:

```sh
strings target/kengine | grep -w KENG
```

prints nothing. The letters are not missing from the game; they are not stored
as text. In `savegame.c`, the function that writes the marker packs the four
characters into one 32-bit number:

```c
uint32_t want = 0;
for (int i = 0; i < 4; ++i)
  want |= (uint32_t)(unsigned char)name[i] << (8 * i);
```

Because the marker is a compile-time constant, the compiler turns `"KENG"` into the
number `0x474e454b` and never keeps the letters. `strings` only finds text that is
actually stored as text. You confirm the marker a different way — by reading the
first four bytes of a real save, where they appear as the bytes you expect:

```sh
xxd -l 4 docs/sample.sav
```

```text
00000000: 4b45 4e47                                KENG
```

The chunk tags, though, **are** stored as text, because the code keeps them in an
array and looks them up at run time. `strings` finds them sitting together:

```sh
strings -t x -n 3 target/kengine | grep -wE 'PLYR|WRLD|SECT|ENTS|STAT'
```

```text
10d038  PLYR
10d03d  WRLD
10d042  SECT
10d047  ENTS
10d04c  STAT
```

That is the `NAMES` array from `savegame.c`, in file order, exactly the order the
chunks appear in a save. Knowing which words are text and which are folded into
constants tells you how far `strings` alone can take you.

## Checkpoint

- You listed the save and menu strings with `strings -t x` and recognized the two
  refusal messages from the save system.
- You turned a string's file offset into an address, and followed it in Ghidra to
  the function that uses it.
- You can explain why "KENG" does not appear in `strings` but `PLYR` and the other
  chunk tags do.

---

Back: [Chapter 10 - Records in the Program](chapter-10-records-in-memory.md)  
Next: [Chapter 12 - Reading Without Symbols](chapter-12-reading-without-symbols.md)
