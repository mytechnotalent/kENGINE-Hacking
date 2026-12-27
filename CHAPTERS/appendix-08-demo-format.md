# Appendix A08 - The Demo Format

> Part of [kENGINE Hacking](README.md). Reference — come back to it as you work.

A demo is a recorded level: the starting conditions, then one packed command per
step. The layout below matches `demofile.c` and `demo.h`. All numbers are
little-endian.

## The file

A demo file begins with six bytes: a four-byte magic and a two-byte format number.

| Offset | Size | Field | Value |
| --- | --- | --- | --- |
| 0x00 | 4 | magic | `0x4D45444B` (the bytes `4b 44 45 4d`, "KDEM") |
| 0x04 | u16 | format | 1 (`DEMO_FORMAT`) |

After that comes the head, then a `u32` command-byte count and the command bytes,
then a four-byte reflected CRC-32 (`0xEDB88320`) over everything before it. A wrong
magic or a bad checksum is read as **damaged**.

## The head (demo_head_t)

Written by `io_head`, in this order:

| Field | Type | What it is |
| --- | --- | --- |
| `game` | 24 chars | The game version text, such as "1.1.0". |
| `campaign` | 24 chars | The campaign's short name; empty for the main one. |
| `map` | u32 | Checksum of the map file. |
| `level` | int | Level in the campaign, from 0. |
| `skill` | int | Difficulty (0, 1 or 2). |
| `carrying` | bool | Whether the player brought something into the level. |
| `carry` | player | What the player carried: health, weapon, ammunition, owned weapons. |
| `steps` | int | Number of recorded commands. |
| `end` | u32 | Checksum of the simulation after the last step. |

## Why a demo can be refused (demo_state_t)

`demo_load` and `demo_enter` return one of these. Each has a sentence for the player
(from the `TEXTS` table in `demo.c`).

| State | Meaning |
| --- | --- |
| `DEMO_OK` | The demo is good. |
| `DEMO_MISSING` | There is no file. |
| `DEMO_DAMAGED` | The file is cut off, has a wrong magic, a bad checksum, or a command that makes no sense. |
| `DEMO_OLD` | The file is in another format version. |
| `DEMO_GAME` | It was recorded with another version of the game. |
| `DEMO_LEVEL` | The level is not installed. |
| `DEMO_MAP` | The map is not the same one the demo was recorded on. |

Like a save, a demo is checked twice: the checksum proves the file is whole, and then
`sane_head` and `sane_command` prove every number in it could come from play.

---

[Back to the index](README.md)
