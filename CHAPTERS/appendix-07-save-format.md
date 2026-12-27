# Appendix A07 - The KENG Save Format

> Part of [kENGINE Hacking](README.md). Reference — come back to it as you work.

A kENGINE save is one **header**, five **chunks** in a fixed order, and a four-byte
checksum at the very end. The layout below matches `savegame.c`. All numbers are
little-endian (lowest byte first). The field offsets are the same on every build;
the **values** shown are from the real save this book uses.

## The header and the start of PLYR

```sh
xxd -l 64 real.sav
```

```text
00000000: 4b45 4e47 0200 0000 0500 0000 504c 5952  KENG........PLYR
00000010: 7f00 0000 0000 2040 0000 8441 0000 0000  ...... @...A....
00000020: 0000 0000 db0f c93f 0000 0000 0000 c842  .......?.......B
00000030: 0000 0000 0000 003f 0000 0000 0000 0000  .......?........
```

| Offset | Size | Field | Value in this save |
| --- | --- | --- | --- |
| 0x00 | 4 | magic | `KENG` |
| 0x04 | u16 | version | 2 |
| 0x06 | u16 | flags | 0 |
| 0x08 | u32 | chunk count | 5 |
| 0x0c | 4 | first chunk tag | `PLYR` |
| 0x10 | u32 | PLYR size | 127 (0x7f) |
| 0x14 | f32 | player pos.x | 2.5 |
| 0x18 | f32 | player pos.y | 16.5 |
| 0x1c | f32 | player z | 0.0 |
| 0x20 | f32 | player vz | 0.0 |
| 0x24 | f32 | player yaw | ~1.5708 |
| 0x28 | f32 | player pitch | 0.0 |
| 0x2c | f32 | **health.hp** | 100.0 |
| 0x30 | f32 | health.armor | 0.0 |
| 0x34 | f32 | health.absorb | 0.5 |
| 0x38 | f32 | cooldown | 0.0 |

After `cooldown` the PLYR chunk keeps going with belongings: the current weapon
(int), one `bool` per weapon owned, and the ammunition and keys. The ten floats above
are the ones the book edits.

## The chunks and the tail

Each chunk is a four-letter tag, a `u32` size, then its data. They come in this order:

```text
PLYR   the player, now and carried into the level
WRLD   level number, difficulty, time, the RNG state, secrets, the map sum
SECT   the height and movement of every sector
ENTS   every enemy, item and projectile
STAT   the counters and totals of the run
```

The **last four bytes** of the file are a reflected CRC-32 (polynomial
`0xEDB88320`) over every byte before them. Change any field and that checksum must
be recomputed, or the game calls the file damaged (see Appendix A09).

---

[Back to the index](README.md)
