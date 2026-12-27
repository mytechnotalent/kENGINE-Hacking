# Tools

Small programs you build and use through the book. Build the C ones with clang.

## kcrc.c — the save and demo checksum

```sh
clang -std=c11 -O2 kcrc.c -o kcrc
./kcrc --save your.sav      # compare the stored checksum with the computed one
./kcrc file                 # just print the checksum of a whole file
```

It is the reflected CRC-32 with polynomial `0xEDB88320`, the same one `codec_crc`
computes in the game. On a real save it prints `match`.

## ksave.py — read and edit a KENG save

```sh
python3 ksave.py show your.sav              # the header and the PLYR fields
python3 ksave.py setf your.sav 0x2c 75 out.sav   # set health.hp to 75, fix the checksum
python3 ksave.py seti your.sav OFF N out.sav     # set an int field, fix the checksum
```

`setf` and `seti` recompute the checksum for you, so the edited file passes the
game's first check. Whether the game then *loads* it depends on the sanity rules —
that is the lesson of Part 4.
