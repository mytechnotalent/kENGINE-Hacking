# Chapter 22 - The Save File by Hand

> **Before you start:** [Chapter 21 - Why the Signature Matters](chapter-21-why-signing-matters.md)
>
> **Goal:** Read the KENG header, the version, the chunk count and the five chunks of a real save you make.
>
> **Files:** `target/src/savegame.c`, `target/src/savegame.h`, `tools/ksave.py`

A save file is a run of bytes on a disk. Nothing in it is secret, and nothing in
it is magic. This chapter reads the start of a real save with `xxd`, names every
byte of the header, and finds the first of the five chunks. The code that wrote
those bytes is `io_header` and `io_chunk` in `savegame.c`, so you can check every
field against the source instead of guessing.

## One real save to read

The book works from one real save of 25951 bytes, `docs/sample.sav`. Every save the
game writes has the same shape, so a save of your own works the same way. Look at
its first lines as raw bytes:

```sh
xxd docs/sample.sav | head
```

```text
00000000: 4b45 4e47 0200 0000 0500 0000 504c 5952  KENG........PLYR
00000010: 7f00 0000 0000 2040 0000 8441 0000 0000  ...... @...A....
00000020: 0000 0000 db0f c93f 0000 0000 0000 c842  .......?.......B
00000030: 0000 0000 0000 003f 0000 0000 0000 0000  .......?........
00000040: 0100 0000 3200 0000 0000 0000 0000 0000  ....2...........
00000050: 0000 0000 0000 0000 0000 0000 0000 0000  ................
00000060: 0000 0000 0000 0000 0000 0000 0000 0000  ................
00000070: 0000 0000 0000 0000 0000 0000 0000 0000  ................
00000080: 0000 0000 0000 0000 0000 0000 0000 0000  ................
00000090: 0000 0057 524c 44ac 2000 0000 0000 0001  ...WRLD. .......
```

The left column is the offset in the file, in hex. The middle is the bytes. The
right is those same bytes read as letters, with a dot for anything that cannot be
printed. You can already read `KENG` and `PLYR` on the right.

## The header: twelve bytes

The first twelve bytes are the header. `io_header` writes them in this order:

```c
static void io_header(codec_t *c) {
  uint16_t version = SAVE_VERSION, flags = 0;
  uint32_t count = CHUNKS;
  io_name(c, "KENG");
  codec_u16(c, &version), codec_u16(c, &flags), codec_u32(c, &count);
  c->ok = c->ok && version == SAVE_VERSION && count == CHUNKS;
}
```

Line them up with the bytes at offset 0:

| Offset | Bytes         | Field   | Meaning        |
|--------|---------------|---------|----------------|
| 0x00   | `4b 45 4e 47` | magic   | the letters `KENG` |
| 0x04   | `02 00`       | version | 2              |
| 0x06   | `00 00`       | flags   | 0              |
| 0x08   | `05 00 00 00` | chunks  | 5              |

Numbers of more than one byte are stored lowest byte first. This is called
little-endian, and the codec writes every number that way. So `02 00` is the number
2, and `05 00 00 00` is the number 5, not 0x05000000.

Read the last line of `io_header` again. When the save is loaded, the reader refuses
any file whose version is not `SAVE_VERSION` (which is 2) or whose chunk count is not
5. The `flags` field is read but not checked, and here it is 0.

## The first chunk

After the header come five chunks, always in the same order. `savegame.c` lists them:

```c
static const char NAMES[CHUNKS][5] = {"PLYR", "WRLD", "SECT", "ENTS", "STAT"};
```

`io_chunk` writes one chunk: its four-letter name, then a four-byte size, then the
content.

```c
static void io_chunk(codec_t *c, game_t *g, int i) {
  io_name(c, NAMES[i]);
  codec_t mark = *c;
  uint32_t size = 0;
  codec_u32(c, &size), FUNCS[i](c, g);
  close_chunk(c, &mark, size);
}
```

The size starts as 0 and is filled in by `close_chunk` once the content is written,
so the writer does not need to know the size ahead of time. Match that to the bytes
at offset 0x0c:

| Offset | Bytes         | Field | Meaning            |
|--------|---------------|-------|--------------------|
| 0x0c   | `50 4c 59 52` | name  | the letters `PLYR` |
| 0x10   | `7f 00 00 00` | size  | 127                |
| 0x14   | ...           | data  | 127 bytes of player state |

So the `PLYR` content runs from offset 0x14 to 0x92. Add them up: 0x14 + 127 = 0x93.
Look at the dump at offset 0x90 and you can see `WRLD` starting at 0x93, right where
the math says the next chunk begins. The reader uses the same arithmetic in
`close_chunk` and refuses the file if the size written does not match the bytes used.

## The checksum at the end

The five chunks are followed by four more bytes that are not game state at all: a
checksum over everything before them. In this file they are `fd 46 46 a2`, which
read back to front is `a24646fd`. Chapter 23 rebuilds that number from scratch.

## Checkpoint

- You can point to the magic, the version, the flags and the chunk count in a hex
  dump of a real save, and say which of them the reader checks.
- You can name the five chunks in order and find where `PLYR` ends and `WRLD` begins.
- You can explain why numbers in the file are stored lowest byte first.

---

Back: [Chapter 21 - Why the Signature Matters](chapter-21-why-signing-matters.md)  
Next: [Chapter 23 - The Checksum](chapter-23-the-checksum.md)
