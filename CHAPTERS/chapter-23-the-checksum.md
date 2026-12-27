# Chapter 23 - The Checksum

> **Before you start:** [Chapter 22 - The Save File by Hand](chapter-22-the-save-by-hand.md)
>
> **Goal:** Rebuild codec_crc in a small program and verify the checksum of a real save.
>
> **Files:** `target/src/codec.c`, `tools/kcrc.c`

A save file ends with four bytes that are not part of the game state: a checksum.
The game computes it over everything else and refuses the file if it does not match.
This chapter rebuilds that checksum in a tiny program of your own and proves it
agrees with the game's, byte for byte.

## The game's checksum

In `codec.c`, `codec_crc` is a **reflected CRC-32** with the polynomial
`0xEDB88320` — the same one used by zip, PNG and Ethernet:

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

It walks the data a **bit** at a time, folds the polynomial in whenever the low bit
is set, mixes in a fresh byte every eighth step, and inverts the result. Written the
usual byte-at-a-time way, it is the same number:

```c
uint32_t kcrc(const uint8_t *data, size_t size) {
  uint32_t crc = 0xFFFFFFFFu;
  for (size_t i = 0; i < size; ++i) {
    crc ^= data[i];
    for (int b = 0; b < 8; ++b)
      crc = (crc >> 1) ^ (0xEDB88320u & (0u - (crc & 1u)));
  }
  return ~crc;
}
```

That is the heart of `tools/kcrc.c`.

## Build it and check a real save

Make a real save first (any save the game writes; the book uses one of 25951
bytes). Then:

```sh
cd tools
clang -std=c11 -O2 kcrc.c -o kcrc
./kcrc --save your.sav
```

`--save` reads the last four bytes as the stored checksum and computes the checksum
of everything before them:

```text
stored   a24646fd
computed a24646fd
match
```

The stored bytes are the four at the end of the file, little-endian: the file ends
`fd 46 46 a2`, which read back-to-front is `a24646fd`.

## Why a checksum is not a lock

A checksum catches **accident** — a file cut short, a flipped bit, a bad copy. It
catches nothing on purpose, because anyone who changes the file can compute the new
checksum and write it in. You will do exactly that in Chapter 25. The real question —
can a *correct-looking* file still be refused? — is answered in Chapter 26.

## Checkpoint

- You can explain what polynomial the save checksum uses and that it covers every
  byte but the last four.
- Your `kcrc` prints `match` on a real save.
- You can say in one sentence why a matching checksum does not make a file genuine.

---

Back: [Chapter 22 - The Save File by Hand](chapter-22-the-save-by-hand.md)  
Next: [Chapter 24 - Reading a Save](chapter-24-reading-a-save.md)
