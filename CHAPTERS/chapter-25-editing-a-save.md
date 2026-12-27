# Chapter 25 - Editing a Save

> **Before you start:** [Chapter 24 - Reading a Save](chapter-24-reading-a-save.md)
>
> **Goal:** Change a value, fix the checksum, and watch the game accept the file.
>
> **Files:** `tools/ksave.py`, `tools/kcrc.c`

Chapter 23 proved that a save ends with a checksum, and that anyone who changes the
file can compute the new checksum and write it in. This chapter does exactly that:
it changes one value, fixes the checksum, and shows the game accepting the file. It
also draws the line that Chapter 26 crosses, between a file that is intact and a
file the game will actually load.

## Change a value and fix the checksum

`ksave.py setf` sets a float at an offset and then recomputes the checksum over the
whole file, so the edited file passes the game first check. Work on a copy, never on
a save you care about. Set the player health at offset 0x2c to 75:

```sh
python3 tools/ksave.py setf docs/sample.sav 0x2c 75 legal.sav
```

```text
wrote legal.sav, checksum 4f98e379
```

The new checksum, `4f98e379`, is different from the original `a24646fd`, because the
bytes it covers are different now. That is the whole point of a checksum.

## Prove the checksum matches

Check the edited file with your own `kcrc` from Chapter 23. It reads the last four
bytes as the stored checksum and computes the checksum of everything before them:

```sh
clang -std=c11 -O2 tools/kcrc.c -o kcrc
./kcrc --save legal.sav
```

```text
stored   4f98e379
computed 4f98e379
match
```

It matches. To see what `setf` saved you, edit the byte by hand without fixing the
checksum and check again. The stored value is still the old one, so it fails:

```text
stored   a24646fd
computed e3a2832c
MISMATCH
```

This is the difference between an edit the game will consider and an edit it throws
out at once. A changed byte with the old checksum is read as a damaged file.

## Does the game load it?

A matching checksum clears the first gate. Whether the game then loads the file is a
separate question, answered by the sanity rules in Chapter 26. For this edit the
answer is yes. Loaded with the game own loader, as recorded in `docs/FACTS.txt`,
`legal.sav` is ACCEPTED, because 75 is a health value the game can reach in honest
play.

```text
legal.sav       ACCEPTED
```

## The bridge to Chapter 26

Now set the same field to something no play can produce, 9999 health, and fix the
checksum the same way:

```sh
python3 tools/ksave.py setf docs/sample.sav 0x2c 9999 impossible.sav
./kcrc --save impossible.sav
```

```text
stored   ebaba0a1
computed ebaba0a1
match
```

The checksum matches here too. The file is intact. But the number inside is one the
game knows it never writes, and the loader refuses it with a different message. That
second check, and why a perfect checksum cannot save this file, is Chapter 26.

## Checkpoint

- You changed a field with `setf` and showed `kcrc` prints `match` on the result.
- You showed that the same change without a fixed checksum prints `MISMATCH`.
- You can say why a matching checksum lets the game consider a file, but does not by
  itself make the game load it.

---

Back: [Chapter 24 - Reading a Save](chapter-24-reading-a-save.md)  
Next: [Chapter 26 - The Sanity Rules](chapter-26-the-sanity-rules.md)
