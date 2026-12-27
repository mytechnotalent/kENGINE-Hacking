# Chapter 09 - Finding the Data Tables

> **Before you start:** [Chapter 08 - Reading the Simulation](chapter-08-reading-sim-tick.md)
>
> **Goal:** Find the WEAPONS, KINDS and SKILL_DAMAGE tables as bytes in the program and decode them back into the structs from defs.c.
>
> **Files:** `target/src/defs.c`, `target/src/defs.h`

A program's numbers have to live somewhere. The kENGINE game keeps its weapon
stats, enemy stats and skill factors in plain tables, and those tables sit in the
program as rows of bytes. This chapter finds three of them — `WEAPONS`, `KINDS` and
`SKILL_DAMAGE` — and turns the bytes of `WEAPONS` back into the rows you can read in
`defs.c`.

## The tables in the source

Open `target/src/defs.c`. `WEAPONS` is an array of `weapon_def_t`, one row per
weapon:

```c
const weapon_def_t WEAPONS[WEAPON_COUNT] = {
    {"pistol",   AMMO_BULLETS, 1, 12.0f, 0.01f, 0.35f,  0.0f},
    {"shotgun",  AMMO_SHELLS,  7,  9.0f, 0.09f, 0.90f,  0.0f},
    {"chaingun", AMMO_BULLETS, 1, 11.0f, 0.04f, 0.10f,  0.0f},
    {"launcher", AMMO_ROCKETS, 1, 90.0f, 0.0f,  0.80f, 14.0f},
};
```

The shape of one row is in `defs.h`:

```c
typedef struct {
  const char *name; // 8 bytes: a pointer to the name
  ammo_t ammo;      // 4 bytes: which ammunition (an enum is an int)
  int pellets;      // 4 bytes: rays or projectiles per shot
  float damage;     // 4 bytes: damage per pellet
  float spread;     // 4 bytes: sideways angle
  float cooldown;   // 4 bytes: seconds between shots
  float speed;      // 4 bytes: projectile speed, 0 for instant
} weapon_def_t;
```

Add it up: 8 + 4 + 4 + 4 + 4 + 4 + 4 = 28 bytes of fields. The pointer needs an
8-byte start, so the compiler rounds the whole row up to **32 bytes**. Remember 32;
it tells you where each row begins.

## Find the tables by name

`nm` lists named data as well as named code. Ask it for the three tables:

```sh
nm target/kengine | grep -iE 'WEAPONS|KINDS|SKILL_DAMAGE'
```

On the machine where this book was made:

```text
000000010011c3a8 S _KINDS
000000010010cf40 s _SKILL_DAMAGE
000000010011c328 S _WEAPONS
```

Two things to notice. `WEAPONS` and `KINDS` have a capital `S` — a data symbol that
other files can see (both are `extern` in `defs.h`). `SKILL_DAMAGE` has a lowercase
`s` — a **local** symbol, visible only in its own file, because in `player.c` it is
declared `static`. The addresses are from this one build; yours will be different,
so you find these by name, never by address.

## Which section holds them

A table lives in a read-only data section. To dump the right one you need to know
which. `otool -l` lists the sections and their address ranges:

```sh
otool -l target/kengine | grep -A4 'sectname __const'
```

```text
  sectname __const
   segname __TEXT
      addr 0x000000010010ce70
  sectname __const
   segname __DATA_CONST
      addr 0x000000010011c000
```

`WEAPONS` at `0x10011c328` and `KINDS` at `0x10011c3a8` fall inside
`__DATA_CONST,__const` (which starts at `0x10011c000`). `SKILL_DAMAGE` at
`0x10010cf40` falls inside `__TEXT,__const`. On your build the ranges differ, but
the rule is the same: match the symbol's address to the section that contains it.

## Dump the WEAPONS bytes

Dump the section that holds `WEAPONS`:

```sh
otool -s __DATA_CONST __const target/kengine
```

Find the line at the `WEAPONS` address. The row begins at `0x10011c328`, which is in
the middle of a printed line (each line shows 16 bytes). Here is that line and the
two after it, on this build:

```text
000000010011c320  000ef426 00100000 000ef43d 00400000
000000010011c330  00000000 00000001 41400000 3c23d70a
000000010011c340  3eb33333 00000000 000ef444 00400000
```

`otool` prints each group as a 32-bit **word**, already turned the right way round
for reading. Starting at `0x10011c328`, the first row's eight words are:

```text
000ef43d 00400000   name  (an 8-byte pointer)
00000000            ammo     = 0   -> AMMO_BULLETS
00000001            pellets  = 1
41400000            damage   (a float)
3c23d70a            spread   (a float)
3eb33333            cooldown (a float)
00000000            speed    (a float)
```

## Decode the floats

The three `414...` kind of words are **floats** — a 32-bit pattern that stands for a
number with a fraction (the IEEE-754 form). You do not decode them by hand; let a
tool read the pattern:

```sh
python3 -c "import struct; print(struct.unpack('>f', bytes.fromhex('41400000'))[0])"
```

```text
12.0
```

Do the same for `3c23d70a`, `3eb33333` and the rest:

```text
41400000 -> 12.0     (damage)
3c23d70a -> 0.0099.. (spread, written 0.01f)
3eb33333 -> 0.3499.. (cooldown, written 0.35f)
00000000 -> 0.0      (speed)
```

Put the pieces together and the first row reads: name "pistol", ammo `AMMO_BULLETS`,
1 pellet, 12 damage, 0.01 spread, 0.35 cooldown, 0 speed. That is exactly the first
line of `WEAPONS` in `defs.c`. The name word `000ef43d` points into the text
section; dump it (Chapter 11) and you find the string `pistol`.

## Verify the rest and the other tables

Step 32 bytes at a time and decode each of the four rows. They come out as
`pistol`, `shotgun` (7 pellets, 9 damage), `chaingun` (11 damage) and `launcher`
(90 damage, speed 14) — the whole table, byte for byte the same as `defs.c`.

`SKILL_DAMAGE` is shorter. It is three floats in `__TEXT,__const`:

```text
3f000000 3f800000 3fc00000   ->   0.5   1.0   1.5
```

which is `{0.5f, 1.0f, 1.5f}` from `player.c` — the easy, normal and hard damage
factors you saw `player_hurt` read in Chapter 02. `KINDS` works the same way with a
bigger row (a pointer, eight floats and an `int`, 48 bytes each); decode its first
enemy row and you get `"enemy_grunt"`, 30 health, and the rest of that line of
`defs.c`.

The byte at file offset `0x11c338` — the `12.0` of `WEAPONS[0].damage` — is the very
value the CrackMe in Chapter 36 changes to make the pistol stronger. Finding the
table is the first step to understanding that edit.

## Checkpoint

- You found `WEAPONS`, `KINDS` and `SKILL_DAMAGE` by name with `nm`, and saw which
  is `extern` and which is `static` from the `S`/`s` flag.
- You dumped the `WEAPONS` bytes with `otool -s` and decoded the first row into the
  struct from `defs.c`.
- You can turn a float word like `41400000` into `12.0` with a one-line tool.

---

Back: [Chapter 08 - Reading the Simulation](chapter-08-reading-sim-tick.md)  
Next: [Chapter 10 - Records in the Program](chapter-10-records-in-memory.md)
