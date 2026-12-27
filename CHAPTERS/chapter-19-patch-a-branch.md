# Chapter 19 - Patch a Branch

> **Before you start:** [Chapter 18 - Change a Constant](chapter-18-change-a-constant.md)
>
> **Goal:** Turn one decision in player_hurt and see the self-check health line change.
>
> **Files:** `target/src/player.c`

In Chapter 18 you changed a **number**. This chapter changes an **instruction**.
You will take one decision inside `player_hurt` and turn it off, on a throwaway copy,
then run the self-check. The surprise is what does *not* happen: the step counts and
the health barely move. That teaches something important — not every instruction you
can patch actually matters to the game's logic. You delete the copy when you are
done.

## The instruction we turn off

Chapter 02 showed that the C line `s->events |= EV_HURT;` in `player.c` becomes one
`arm64` instruction:

```text
orr    w8, w8, #0x10        ; s->events |= EV_HURT   (EV_HURT is 0x10)
```

`orr` means "bitwise OR". This one sets a single bit (`0x10`) in `s->events` to
record "the player was hurt this step." If we replace it with a `nop` ("no
operation", an instruction that does nothing), the bit never gets set.

## Find it, do not memorize it

`player_hurt` has a name, so you can disassemble it by name and let the tool print
the address of each instruction:

```sh
cd target
otool -tV kengine | sed -n '/^_player_hurt:/,/ret/p'
```

On this build the middle of the function looks like this:

```text
000000010000a5a4	bl	_health_damage
000000010000a5a8	ldr	w8, [x20, #0xf60]
000000010000a5ac	orr	w8, w8, #0x10
000000010000a5b0	str	w8, [x20, #0xf60]
000000010000a5b4	add	x0, x19, x21
000000010000a5b8	bl	_health_dead
```

The `orr w8, w8, #0x10` is the line you want. Its address is `0x10000a5ac`. The
program's code starts at memory address `0x100000000`, so its file offset is
`0x10000a5ac - 0x100000000 = 0xa5ac`. Check the raw bytes there:

```sh
xxd -s 0xa5ac -l 4 kengine
```

```text
0000a5ac: 0801 1c32                                ...2
```

Those four bytes, `08 01 1c 32`, are the `orr w8, w8, #0x10` instruction. On `arm64`
every instruction is exactly four bytes, which is what makes this kind of swap
possible. The bytes for a `nop` are always `1f 20 03 d5`.

## Make a copy and patch the branch

```sh
cp kengine study-19
python3 -c "
f = open('study-19','r+b')
f.seek(0xa5ac); print('was', f.read(4).hex())
f.seek(0xa5ac); f.write(bytes([0x1f, 0x20, 0x03, 0xd5]))
f.seek(0xa5ac); print('now', f.read(4).hex())
f.close()
"
codesign -f -s - study-19
```

```text
was 08011c32
now 1f2003d5
```

Disassemble the copy to confirm the instruction is gone:

```sh
otool -tV study-19 | grep -A1 '10000a5a8'
```

```text
000000010000a5a8	ldr	w8, [x20, #0xf60]
000000010000a5ac	nop
```

## Run it, and notice nothing changes

```sh
HOME=/tmp/kstudy ./study-19 --check
```

```text
campaign: 6 of 6 levels finished in 23826 steps
annex: 2 of 2 levels finished in 1944 steps
level 1, skill 1: 1728 steps, 8 kills, 100 health
check: ok
```

Those are the **same** numbers as the clean game. The step counts did not move, and
health is still 100. You removed an instruction and the self-check result is
identical.

## Why it did not matter

Find who reads the bit you stopped setting:

```sh
grep -rn 'EV_HURT' src/*.c
```

```text
player.c:108:  s->events |= EV_HURT;
polish.c:242:  if (s->events & EV_HURT)
```

Only one place reads it — `polish.c`, in a function named `feel`:

```c
if (s->events & EV_HURT)
  p->red = fmaxf(p->red, part), p->shake = fmaxf(p->shake, part);
```

`EV_HURT` only drives `p->red` (the red flash on screen) and `p->shake` (the screen
shake). Those belong to the drawing layer, not the simulation. The self-check plays
the simulation with no window and no drawing, so it never calls `feel`. The damage
still happened — `health_damage` ran one instruction earlier, untouched — only the
red flash is gone. That is why the numbers stand still.

This is a real lesson for reverse engineering: patching an instruction proves you
*can*, but you still have to know what that instruction feeds. Chapter 20 follows
this exact change back to its C line both ways.

## Put it back

```sh
rm study-19
```

## Checkpoint

- You found the `orr w8, w8, #0x10` in `player_hurt` by name and worked out its file
  offset from its address.
- You replaced it with a `nop` (`1f 20 03 d5`) in a copy, re-signed it, and ran
  `--check`.
- You explained why the step counts did not change: `EV_HURT` only drives the red
  flash in `polish.c`, which the self-check never draws.

---

Back: [Chapter 18 - Change a Constant](chapter-18-change-a-constant.md)  
Next: [Chapter 20 - From the Binary Back to the Source](chapter-20-binary-to-source.md)
