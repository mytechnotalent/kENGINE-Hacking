# Appendix A09 - The Checksum and the Sanity Rules

> Part of [kENGINE Hacking](README.md). Reference — come back to it as you work.

kENGINE checks a file twice. First the **checksum** proves the file was not
damaged. Then the **sanity rules** prove the numbers inside could have come from
playing. This page is the quick reference for both.

## The checksum

There is one checksum in the whole game: a **reflected CRC-32** with the polynomial
`0xEDB88320`, in `codec_crc` (`codec.c`). It starts at `0xFFFFFFFF`, folds in
every byte, and inverts the result at the end. It is the same CRC-32 used by zip and
PNG.

```c
uint32_t codec_crc(const uint8_t *data, size_t size) {
  uint32_t crc = 0xFFFFFFFFu;
  for (size_t i = 0; i < size * 8; ++i) {
    crc ^= i % 8 == 0 ? data[i / 8] : 0u;
    crc = (crc >> 1) ^ (0xEDB88320u & (0u - (crc & 1u)));
  }
  return ~crc;
}
```

Saves and demos both end with this checksum over all their earlier bytes. A checksum
catches accidents (a cut-off file, a flipped bit). It catches nothing on purpose,
because anyone who edits the file can compute the new checksum.

## The sanity rules

`sane_level` (`sane.c`) runs these in order and returns the first one that is broken.
The message is what the player sees. "The player" and "a thing" mean the state read
from the file.

| Rule (message when broken) | What it checks |
| --- | --- |
| the player has what nobody can have | Weapon is owned and valid; ammunition, health and armor stay within their maximums. |
| the player is dead | Health is above zero; you cannot save after dying. |
| the player falls or waits too long | Fall speed, pitch, turn and weapon cooldown stay within believable limits. |
| the player is in a wall | The player stands on the map and in no wall. |
| a thing cannot exist | Every entity has a real kind, a place on the map, and a believable speed and timer. |
| an enemy is half dead or in a wall | Each enemy's health fits its kind, its dead flag matches its health, and it stands in open space. |
| a sector is not in its place | Each sector is at its map height, or partway along a legal move. |
| the player is squeezed | The player fits between the floor and the ceiling. |
| the counters do not add up | Kills, items, secrets and score are non-negative and add up to the level's totals. |

Because the game's own rules decide what "a real save" means, reading `sane.c` tells
you exactly where the edges are.

---

[Back to the index](README.md)
