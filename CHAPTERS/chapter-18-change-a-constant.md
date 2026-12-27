# Chapter 18 - Change a Constant

> **Before you start:** [Chapter 17 - Mapping the Enemies](chapter-17-mapping-the-enemies.md)
>
> **Goal:** Raise a weapon damage value in a copy of the program and watch the self-check finish faster.
>
> **Files:** `target/src/defs.c`

This chapter makes your first change to the program. You will raise the damage of
the pistol in a **throwaway copy** of the game, re-sign it, and run the self-check
to see the campaign finish in fewer steps. The point is not a stronger pistol. The
point is to prove you can find a value in the compiled program, change it on purpose,
and measure the result. When you are done you delete the copy, so nothing you share
is ever changed.

## Find the table, do not memorize it

The weapon numbers live in `defs.c` in a table named `WEAPONS`:

```c
const weapon_def_t WEAPONS[WEAPON_COUNT] = {
    {"pistol", AMMO_BULLETS, 1, 12.0f, 0.01f, 0.35f, 0.0f},
    {"shotgun", AMMO_SHELLS, 7, 9.0f, 0.09f, 0.90f, 0.0f},
    ...
};
```

The first row is the pistol, and its fourth field is `12.0f` — the damage. You are
going to change that `12.0f` to `20.0f`. First you must find where it sits in the
file. The table has a name, so `nm` tells you its address:

```sh
cd target
nm kengine | grep WEAPONS
```

```text
000000010011c328 S _WEAPONS
```

That is a **memory** address, not a place in the file. To turn it into a file offset,
find the section the table lives in. `WEAPONS` is a `const` table, so it is in a
`__const` section:

```sh
otool -l kengine | grep -A4 '__const'
```

```text
  sectname __const
   segname __DATA_CONST
      addr 0x000000010011c000
      size 0x0000000000002e10
    offset 1163264
```

The section starts at memory address `0x10011c000` and at file offset `1163264`
(which is `0x11c000`). So the file offset of any address in it is

```text
file offset = 0x11c000 + (address - 0x10011c000)
            = 0x11c000 + (0x10011c328 - 0x10011c000)
            = 0x11c000 + 0x328
            = 0x11c328
```

That is where `WEAPONS[0]` begins **on this build**. Yours may differ; the method
does not.

## Walk into the row to the damage

`0x11c328` is the start of the pistol's row. The damage is the fourth field. Read
the struct in `defs.h` to see how far in it sits:

```c
typedef struct {
  const char *name; // 8 bytes (a pointer)
  ammo_t ammo;      // 4 bytes (an int)
  int pellets;      // 4 bytes
  float damage;     // 4 bytes  <- this one
  ...
} weapon_def_t;
```

The name pointer is 8 bytes, `ammo` is 4, `pellets` is 4: that is `8 + 4 + 4 = 16`
(`0x10`) bytes before `damage`. So the damage sits at `0x11c328 + 0x10 = 0x11c338`.
Look at it:

```sh
xxd -s 0x11c338 -l 4 kengine
```

```text
0011c338: 0000 4041                                ..@A
```

Those four bytes are `12.0f` written little-endian. You can check with Python, which
also tells you the bytes for `20.0f`:

```sh
python3 -c "import struct; print(struct.pack('<f',12.0).hex(), struct.pack('<f',20.0).hex())"
```

```text
00004041 0000a041
```

`00004041` matches what `xxd` showed. So `12.0f` is `00 00 40 41` and `20.0f` is
`00 00 a0 41`. You change one byte's worth — `40` becomes `a0` — to turn 12 into 20.

## Make a copy and change it

Never touch `kengine`. Make a uniquely named study copy, poke the four bytes, and
re-sign it (Chapter 21 explains why signing is needed):

```sh
cp kengine study-18
python3 -c "
import struct
f = open('study-18','r+b')
f.seek(0x11c338); print('was', f.read(4).hex())
f.seek(0x11c338); f.write(struct.pack('<f', 20.0))
f.seek(0x11c338); print('now', f.read(4).hex())
f.close()
"
codesign -f -s - study-18
```

```text
was 00004041
now 0000a041
```

## Measure the difference

Run the self-check on the copy. Use a throwaway `HOME` so the copy writes its save
in a scratch folder, not over your own:

```sh
HOME=/tmp/kstudy ./study-18 --check
```

The clean game finishes the campaign in `23826` steps (Chapter 00). The copy with
the stronger pistol:

```text
campaign: 6 of 6 levels finished in 23231 steps
annex: 2 of 2 levels finished in 1829 steps
level 1, skill 1: 1548 steps, 8 kills, 100 health
check: ok
```

The campaign step count dropped from `23826` to `23231`, and level 1 dropped from
`1728` steps to `1548`. A stronger pistol kills enemies sooner, so the self-check's
bot spends fewer steps fighting. You changed four bytes and the whole run got
shorter — a measurable, repeatable effect.

## Put it back

The change lived only in `study-18`. Delete it, and the real game is untouched:

```sh
rm study-18
```

This is the rule for the rest of the book: every patch is on a copy you throw away.
The goal is to understand the program, and later (Part 5) to make its checks
**stronger** — never to hand anyone a changed game.

## Checkpoint

- You turned a table name into a file offset using `nm` and `otool -l`, and walked
  the struct in `defs.h` to reach the `damage` field.
- You changed `12.0f` to `20.0f` in a copy, re-signed it, and ran `--check`.
- You saw the campaign step count fall from `23826` to `23231`, and you deleted the
  copy.

---

Back: [Chapter 17 - Mapping the Enemies](chapter-17-mapping-the-enemies.md)  
Next: [Chapter 19 - Patch a Branch](chapter-19-patch-a-branch.md)
