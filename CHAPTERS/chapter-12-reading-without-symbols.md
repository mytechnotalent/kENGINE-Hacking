# Chapter 12 - Reading Without Symbols

> **Before you start:** [Chapter 11 - Strings as a Map](chapter-11-strings-as-a-map.md)
>
> **Goal:** Redo the earlier lessons on the stripped build and recover the same functions from structure alone.
>
> **Files:** `crackme/kengine-crackme`, `target/kengine`

So far the game kept its names, and names made the work quick: `b player_hurt`,
filter for `sim_tick`, `nm | grep WEAPONS`. A **stripped** program has had those
names thrown away. This chapter redoes the earlier finds on a stripped copy, so you
see what is lost and learn to work without it. The copy is
`crackme/kengine-crackme`: your own game, stripped, with three small changes planted
in it for practice. Everything here is on that practice copy, never on anyone
else's program.

## First, see what stripping took

`nm` lists named symbols. Count the text (code) symbols in your full build and in
the stripped copy with the same command:

```sh
nm target/kengine        | grep -cE ' [Tt] '
nm crackme/kengine-crackme | grep -cE ' [Tt] '
```

On the machine where this book was made:

```text
3515
1
```

Thousands of names in one, a single name in the other. The one that is left is not
even a function you wrote:

```sh
nm crackme/kengine-crackme | grep -vE ' U '
```

```text
0000000100000000 T __mh_execute_header
```

That is only the start of the file. (The ` U ` lines you filtered out are
*imported* names from the system libraries, which have to stay so the program can
link.) The names of `sim_tick`, `player_hurt`, `WEAPONS` — all gone. Asking `nm`
for them finds nothing.

## The behavior is still there

Stripping removes names, not the program. The deterministic self-check still runs:

```sh
cd crackme
./kengine-crackme --check
```

```text
campaign: 6 of 6 levels finished in 30838 steps
annex: 2 of 2 levels finished in 2349 steps
level 1, skill 1: 2200 steps, 8 kills, 92 health
check: ok
```

Compare that with your clean build's `23826` steps and `100` health from Chapter 00.
The numbers are different, so **something changed** — and you learned that with no
names at all, from the same measurement the rest of the book uses. The step count is
your tripwire.

## Find the entry, even with no names

A Mach-O program always records where it begins, in a load command called
`LC_MAIN`, and stripping cannot remove it:

```sh
otool -l crackme/kengine-crackme | grep -A2 LC_MAIN
```

```text
       cmd LC_MAIN
  entryoff 33188
```

`entryoff` is the offset where the code starts. Load the crackme into Ghidra
(Chapter 07) and Ghidra marks that spot `entry` — the one label you always get. From
`entry` you follow calls into the program. But there is a faster way in.

## Let the strings carry the names

Strings survive stripping. The crackme still holds the save messages and the
profiler zone names you met in Chapter 08:

```sh
strings crackme/kengine-crackme | grep -wE 'step|doors|player|This'
```

```text
This save is damaged
This save cannot come from the game
step
doors
player
```

Use them the way Chapter 11 showed. In Ghidra, open **Defined Strings**, find
`"doors"`, and show references to it. The only function that loads `"doors"`,
`"player"`, `"enemies"` and `"shots"` in that order is the one that was called
`sim_tick` — the fixed-step loop from Chapter 08. Its name is gone, but its
**structure** is a fingerprint: clear the events, check the status, then tick the
subsystems in a fixed order. You recognize the function by what it does, and you can
rename it in Ghidra to `sim_tick` so your notes read clearly.

## Find WEAPONS by its shape

`WEAPONS` has no symbol now, so you find it by structure. It is a run of four
32-byte rows in `__DATA_CONST,__const`, each row a pointer, two ints, then four
floats (Chapter 09). Dump that section and look for four weapon-shaped rows in a
row:

```sh
otool -s __DATA_CONST __const crackme/kengine-crackme
```

The rows are still there, and decoding the first one shows the planted change:

```text
... 00000000 00000001 41a00000 ...   row 0: ammo 0, pellets 1, damage 0x41a00000
... 00000001 00000003 41100000 ...   row 1: ammo 1, pellets 3, damage 0x41100000
```

`0x41a00000` is `20.0`, not the `12.0` your clean build had for the pistol, and
row 1's pellet count is `3`, not `7`. Those are two of the three planted changes,
sitting in plain sight — found by matching the **structure** of the table, with no
name to lead you there. (The third plant is a patched instruction, which Chapter 36
chases down.)

## Why this is the real skill

Names are a convenience the author chose to leave in. Structure, strings and
behavior are always there, because the program cannot run without them. A stripped
program is slower to read, not safe from reading — which is the whole point of
Chapter 06's warning that stripping is not protection. You have recovered three
things from a nameless binary: the loop, the table, and the fact that it was
changed.

## Checkpoint

- You reproduced the `nm` difference: thousands of names in your build, one in the
  stripped copy.
- You used `--check` to show the crackme behaves differently, and found its entry
  point from `LC_MAIN`.
- You recovered `sim_tick` from the profiler strings and `WEAPONS` from its 32-byte
  row shape, and spotted two planted changes without a single symbol.

---

Back: [Chapter 11 - Strings as a Map](chapter-11-strings-as-a-map.md)  
Next: [Chapter 13 - Your First Breakpoint](chapter-13-first-breakpoint.md)
