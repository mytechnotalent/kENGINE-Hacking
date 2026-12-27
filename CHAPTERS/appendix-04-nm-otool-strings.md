# Appendix A04 - nm, otool and strings Reference

> Part of [kENGINE Hacking](README.md). Reference — come back to it as you work.

These four tools read a Mach-O file without running it. Every line below was
produced from `target/kengine` on the build this book was made on; your addresses
and offsets will differ.

## nm — list the symbols and their addresses

```sh
nm kengine | grep player_hurt
```

```text
000000010000a56c T _player_hurt
```

The `T` means the symbol is in the text (code) section. The leading underscore is
the C name-mangling macOS adds.

## otool -L — list the libraries the program needs

```sh
otool -L kengine | head -3
```

```text
kengine:
	/System/Library/Frameworks/OpenGL.framework/Versions/A/OpenGL (compatibility version 1.0.0, current version 1.0.0)
	/System/Library/Frameworks/Cocoa.framework/Versions/A/Cocoa (compatibility version 1.0.0, current version 24.0.0)
```

## otool -l — dump the load commands (segments and sections)

```sh
otool -l kengine | grep -A2 'segname __TEXT'
```

```text
  segname __TEXT
   vmaddr 0x0000000100000000
   vmsize 0x000000000011c000
```

## otool -s SEG SECT — dump one section as raw hex

```sh
otool -s __DATA __data kengine | head -2
```

```text
kengine:
Contents of (__DATA,__data) section
```

## strings -t x — print the text, with each one's file offset in hex

```sh
strings -t x kengine | grep 'This save is damaged'
```

```text
f0335 This save is damaged
```

The `f0335` is where that message sits in the file, in hex, on this build.

---

[Back to the index](README.md)
