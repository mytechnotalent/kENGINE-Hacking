# Chapter 36 - The Final Challenge

> **Before you start:** [Chapter 35 - The Threat Model](chapter-35-threat-model.md)
>
> **Goal:** Find three planted changes in a stripped build using only the tools from this book, and write up each one with its address, its instruction and its matching source line.
>
> **Files:** `crackme/`, `tools/`, `lldb/`

This is the whole book in one task. `kengine-crackme` is your game with **three
changes planted in it**, then **stripped** of its names. Your job is to find all
three with the tools you already have. This chapter walks the **method** — it does
not give the answers. Those are in `crackme/ANSWER.md`, to open only after you have
tried.

## Set up your answer key

Your clean build is the key. The crackme is the same program with three edits, so
anything that differs is a lead. Confirm you have the intended binary, then run it
from your build so it finds the game's assets:

```sh
cd target && make && cd ../crackme
shasum -a 256 -c kengine-crackme.sha256
cp kengine-crackme ../target/
cd ../target
codesign -f -s - kengine-crackme
```

(The `codesign` step is from Chapter 32: an edited binary is unsigned, and macOS
will not launch it until it is sealed.)

## Lead 1: run both and compare the numbers

The game measures itself. Run `--check` on each and read the deterministic lines:

```sh
./kengine --check
HOME=/tmp/kh ./kengine-crackme --check
```

On the build this book was made on:

```text
clean     campaign ... 23826 steps     level 1 ... 1728 steps, 8 kills, 100 health
crackme   campaign ... 30838 steps     level 1 ... 2200 steps, 8 kills,  92 health
```

Two numbers moved. The campaign is longer, and level 1 takes more steps and ends
with less health. Both point at the fight — something about how much damage weapons
deal. Two of the three plants are here. (Both runs still end with `check: ok`, so
the crackme is a working game, not a broken one.)

## Lead 2: compare a data table

Weapon numbers live in a table you met in Chapter 09: `WEAPONS`. Find it in **your
clean build** by name, note where it sits, then dump the same bytes from both
binaries and compare:

```sh
nm kengine | grep WEAPONS
otool -s __DATA_CONST __const kengine         > clean.const
otool -s __DATA_CONST __const kengine-crackme > crackme.const
diff clean.const crackme.const
```

The crackme is stripped — `nm` shows none of these names — so you look the table up
in **your** build, learn where it lives, and read the same place in the crackme.
Where the two dumps differ is a planted number. Match each changed field back to its
line in `defs.c`. The exact bytes are yours to write down, not mine to print.

## Lead 3: the change that hides

One plant moves none of the `--check` numbers. You cannot find it by running; you
find it by **reading**. It is a single instruction turned into a **nop** — "no
operation", an instruction that does nothing. From Chapter 02 you know one line of
`player_hurt` by heart:

```text
orr    w8, w8, #0x10        ; s->events |= EV_HURT
```

Disassemble `player_hurt` in your clean build (it resolves by name:
`disassemble --name player_hurt`), then find the same function in the stripped
crackme — by its structure and the calls around it, the way Chapter 12 taught — and
compare it instruction for instruction. The line that has become a `nop` in the
crackme is the third plant. Think about what turning off that one bit does to the
game, and why `--check` can never see it.

## What to hand in

For each of the three changes:

- the **address** in the crackme,
- the **before and after** (bytes, or the instruction),
- the **line of your own source** it changed,
- one sentence on **what it does** to the game.

Then — and only then — open `crackme/ANSWER.md` and check your work.

## Checkpoint

- You built your clean copy, confirmed the crackme's checksum, and showed the
  `--check` difference (`23826` versus `30838` steps).
- You found the two data plants by comparing the `WEAPONS` bytes of both builds,
  and named the source line each one changed.
- You found the code plant by comparing `player_hurt` in both builds, and can say
  why the `--check` numbers never pointed to it.

---

Back: [Chapter 35 - The Threat Model](chapter-35-threat-model.md)  
Next: [kDOOM Development](https://github.com/mytechnotalent/kDOOM-Development)
