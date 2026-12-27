# Answer Key

> Open this only after you have worked the challenge. For instructors and for
> checking your own write-up.

On the build this crackme was made from, `./kengine --check` prints
`campaign: ... 23826 steps` and `level 1, skill 1: 1728 steps, 8 kills, 100
health`. The crackme prints `30838 steps` and `2200 steps, 8 kills, 92 health`,
and still ends with `check: ok`. Two of the three changes cause that difference;
the third does not show in these numbers.

## 1. A weapon hits harder (data)

- **Where:** inside the `WEAPONS` table, the `damage` field of weapon 0 (the
  pistol). File offset `0x11c338` in this build.
- **Change:** the four bytes of a `float`, `12.0f` → `20.0f`
  (`00 00 40 41` → `00 00 a0 41`).
- **Source:** `defs.c`, `WEAPONS[0]`, the `12.0f` in
  `{"pistol", AMMO_BULLETS, 1, 12.0f, 0.01f, 0.35f, 0.0f}`.
- **Effect:** the bot kills faster, so the campaign step count drops.

## 2. A weapon fires fewer pellets (data)

- **Where:** inside `WEAPONS`, the `pellets` field of weapon 1 (the shotgun).
  File offset `0x11c354`.
- **Change:** an `int`, `7` → `3` (`07 00 00 00` → `03 00 00 00`).
- **Source:** `defs.c`, `WEAPONS[1]`, the `7` in
  `{"shotgun", AMMO_SHELLS, 7, 9.0f, 0.09f, 0.90f, 0.0f}`.
- **Effect:** the shotgun is weaker, so the bot takes longer and takes more hits —
  level 1 goes from 1728 to 2200 steps and ends at 92 health instead of 100.

## 3. The pain flag is dropped (code, invisible in the numbers)

- **Where:** inside `player_hurt`. File offset `0xa5ac`.
- **Change:** the instruction `orr w8, w8, #0x10` (set the `EV_HURT` bit so the
  screen flashes red) is replaced by `nop` (`1f 20 03 d5`).
- **Source:** `player_hurt` in `player.c`, the line that adds the hurt event
  (`EV_HURT` is `0x10` in `sim.h`).
- **Effect:** the player still loses health, so `--check`'s numbers do not move;
  only the red flash is gone. This is the change you must find by reading.

## How each one is found

- #1 and #2: build your clean copy, dump the `WEAPONS` bytes from both with
  `otool -s __DATA_CONST __const` (or read the table in Ghidra) and compare.
- #3: the step counts match for the levels where the bot is not hurt, so the
  numbers alone will not point here. Disassemble `player_hurt` in both and compare;
  the `orr` that sets `0x10` is a `nop` in the crackme.
