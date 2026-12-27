#!/usr/bin/env python3
"""ksave - read or edit a kENGINE KENG save file.

  ksave.py show FILE                 print the header and the PLYR fields
  ksave.py setf FILE OFF VALUE OUT    set a float32 at OFF, fix the checksum
  ksave.py seti FILE OFF VALUE OUT    set an int32   at OFF, fix the checksum

The checksum is the reflected CRC-32 (poly 0xEDB88320) over every byte but the
last four, exactly as codec_crc computes it in the game.
"""
import sys, struct

def kcrc(b):
    crc = 0xFFFFFFFF
    for x in b:
        crc ^= x
        for _ in range(8):
            crc = (crc >> 1) ^ (0xEDB88320 & -(crc & 1))
    return (~crc) & 0xFFFFFFFF

def fix(b):
    struct.pack_into('<I', b, len(b) - 4, kcrc(b[:-4]))

PLYR = [('pos.x', 0x14), ('pos.y', 0x18), ('z', 0x1c), ('vz', 0x20),
        ('yaw', 0x24), ('pitch', 0x28), ('health.hp', 0x2c),
        ('health.armor', 0x30), ('health.absorb', 0x34), ('cooldown', 0x38)]

def show(path):
    b = open(path, 'rb').read()
    magic = b[0:4].decode('latin1')
    version, flags = struct.unpack_from('<HH', b, 4)
    chunks, = struct.unpack_from('<I', b, 8)
    print('magic   %s' % magic)
    print('version %d  flags %d  chunks %d' % (version, flags, chunks))
    tag = b[12:16].decode('latin1')
    size, = struct.unpack_from('<I', b, 16)
    print('chunk 0 %s  size %d' % (tag, size))
    for name, off in PLYR:
        v, = struct.unpack_from('<f', b, off)
        print('  %-14s @0x%02x  %g' % (name, off, v))
    stored, = struct.unpack_from('<I', b, len(b) - 4)
    print('checksum %08x (%s)' % (stored, 'ok' if stored == kcrc(b[:-4]) else 'BAD'))

def setv(path, off, value, out, fmt):
    b = bytearray(open(path, 'rb').read())
    struct.pack_into(fmt, b, int(off, 0), value)
    fix(b)
    open(out, 'wb').write(b)
    print('wrote %s, checksum %08x' % (out, struct.unpack_from('<I', b, len(b) - 4)[0]))

def main():
    if len(sys.argv) < 3:
        print(__doc__); return 2
    cmd = sys.argv[1]
    if cmd == 'show':
        show(sys.argv[2])
    elif cmd == 'setf':
        setv(sys.argv[2], sys.argv[3], float(sys.argv[4]), sys.argv[5], '<f')
    elif cmd == 'seti':
        setv(sys.argv[2], sys.argv[3], int(sys.argv[4], 0), sys.argv[5], '<i')
    else:
        print(__doc__); return 2
    return 0

if __name__ == '__main__':
    raise SystemExit(main())
