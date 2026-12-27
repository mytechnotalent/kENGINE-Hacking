# Chapter 24 - Reading a Save

> **Before you start:** [Chapter 23 - The Checksum](chapter-23-the-checksum.md)
>
> **Goal:** Decode one real save field by field into the player position, health, ammo and keys.
>
> **Files:** `target/src/savegame.c`, `tools/ksave.py`

Chapter 22 found the `PLYR` chunk. This chapter reads its first 40 bytes as ten
numbers: where the player stands, which way they look, and how much health they
carry. The tool `ksave.py` does the decoding for you, and `io_player` in
`savegame.c` is the list of fields it follows.

## The order of the fields

`io_player` transfers ten floats, in this exact order:

```c
static void io_player(codec_t *c, player_t *p) {
  codec_float(c, &p->pos.x), codec_float(c, &p->pos.y), codec_float(c, &p->z);
  codec_float(c, &p->vz), codec_float(c, &p->yaw), codec_float(c, &p->pitch);
  codec_float(c, &p->health.hp), codec_float(c, &p->health.armor);
  codec_float(c, &p->health.absorb), codec_float(c, &p->cooldown);
  io_belongings(c, p);
}
```

Each `codec_float` reads four bytes. The first field, `pos.x`, begins right after
the chunk name and size, at offset 0x14. The second begins at 0x18, the third at
0x1c, and so on, four bytes apart.

## Read it with ksave

`ksave.py show` prints the header and every one of those ten fields with its offset:

```sh
python3 tools/ksave.py show docs/sample.sav
```

```text
magic   KENG
version 2  flags 0  chunks 5
chunk 0 PLYR  size 127
  pos.x          @0x14  2.5
  pos.y          @0x18  16.5
  z              @0x1c  0
  vz             @0x20  0
  yaw            @0x24  1.5708
  pitch          @0x28  0
  health.hp      @0x2c  100
  health.armor   @0x30  0
  health.absorb  @0x34  0.5
  cooldown       @0x38  0
checksum a24646fd (ok)
```

This save holds a player standing at x 2.5, y 16.5, on the floor (z 0), not moving
up or down (vz 0), facing a yaw of 1.5708 radians, which is a quarter turn, with
full health (100) and half of an absorb shield (0.5).

## Decode one float by hand

Take `health.hp` at offset 0x2c. In the hex dump from Chapter 22 the four bytes
there are `00 00 c8 42`. Read lowest byte first and they form the 32-bit number
0x42c80000. Those bits, read as an IEEE-754 float, are exactly 100.0. That is why
the game stores health as four bytes and not as the text "100": a float is always
four bytes, whatever the value.

The yaw at 0x24 is `db 0f c9 3f`, or 0x3fc90fdb, which is 1.5708 — the float value
closest to pi divided by 2. You do not have to trust the tool: the bytes say so.

## What comes after the floats

The ten floats take 40 bytes, from 0x14 to 0x3b. The `PLYR` chunk is 127 bytes, so
there are 87 more. `io_player` ends by calling `io_belongings`, which stores the
chosen weapon, a flag for each weapon owned, and the ammunition counts and keys:

```c
static void io_belongings(codec_t *c, player_t *p) {
  codec_int(c, &p->weapon);
  for (int i = 0; i < WEAPON_COUNT; ++i)
    codec_bool(c, &p->owned[i]);
  for (int i = 0; i < 3; ++i)
    codec_int(c, &p->ammo[i]), codec_bool(c, &p->keys[i]);
}
```

After the whole player, the chunk stores one `carrying` flag and a second complete
player, the state carried from one level into the next (`io_plyr`). That second
copy is why the chunk is 127 bytes and not 60. `ksave.py` shows only the ten floats
because those are the ones worth editing, but every other byte has a place in the
same `io_player` order.

## Checkpoint

- You can name the ten floats of `PLYR` in order and give the offset of each.
- You decoded one float from its four bytes by hand and got the value the tool shows.
- You can explain what the 87 bytes after the floats hold, and why the chunk is 127
  bytes long.

---

Back: [Chapter 23 - The Checksum](chapter-23-the-checksum.md)  
Next: [Chapter 25 - Editing a Save](chapter-25-editing-a-save.md)
