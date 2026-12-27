# Chapter 20 - From the Binary Back to the Source

> **Before you start:** [Chapter 19 - Patch a Branch](chapter-19-patch-a-branch.md)
>
> **Goal:** Map a change in the program back to the exact C line that produced it, so you can read a difference both ways.
>
> **Files:** `target/src/`, `target/kengine`

A change you make to the program comes from a line of C someone wrote. A reverse
engineer has to travel that road both ways: from a C line down to the instructions
it became, and from a lone instruction back up to the C line that produced it. This
chapter takes the one change from Chapter 19 — the `orr w8, w8, #0x10` in
`player_hurt` — and walks it in both directions, reading the disassembly next to the
source. Nothing here patches the real game; you only read it.

## The source side

In `player.c`, `player_hurt` is four lines of C:

```c
void player_hurt(sim_t *s, float damage) {
  health_damage(&s->player.health, damage * SKILL_DAMAGE[s->skill]);
  s->events |= EV_HURT;
  if (health_dead(&s->player.health))
    s->status = SIM_DEAD;
}
```

The second line, `s->events |= EV_HURT;`, is the one you turned into a `nop`.

## The binary side

Disassemble the same function from the program (it keeps its name, so no address is
needed):

```sh
cd target
otool -tV kengine | sed -n '/^_player_hurt:/,/ret/p'
```

```text
_player_hurt:
000000010000a56c	stp	x22, x21, [sp, #-0x30]!
...
000000010000a58c	ldrsw	x8, [x20, #0xf54]     ; load s->skill
000000010000a590	adrp	x9, 258
000000010000a594	add	x9, x9, #0xf40        ; address of SKILL_DAMAGE
000000010000a598	ldr	s1, [x9, x8, lsl #2]  ; SKILL_DAMAGE[skill]
000000010000a59c	fmul	s0, s0, s1            ; damage * SKILL_DAMAGE[skill]
000000010000a5a0	add	x0, x0, x21
000000010000a5a4	bl	_health_damage        ; health_damage(...)
000000010000a5a8	ldr	w8, [x20, #0xf60]     ; load s->events
000000010000a5ac	orr	w8, w8, #0x10         ; w8 |= EV_HURT
000000010000a5b0	str	w8, [x20, #0xf60]     ; store s->events
000000010000a5b4	add	x0, x19, x21
000000010000a5b8	bl	_health_dead          ; health_dead(...)
000000010000a5bc	cbz	w0, 0x10000a5c8       ; if not dead, skip
000000010000a5c0	mov	w8, #0x2
000000010000a5c4	str	w8, [x20, #0xf5c]     ; s->status = SIM_DEAD
000000010000a5c8	ldp	x29, x30, [sp, #0x20]
...
000000010000a5d4	ret
```

Lay the two side by side and every C line has a home:

- `health_damage(&..., damage * SKILL_DAMAGE[...])` becomes the run of
  `ldrsw` / `adrp` / `add` / `ldr` / `fmul` ending in `bl _health_damage`.
- `s->events |= EV_HURT;` becomes `ldr w8`, then `orr w8, w8, #0x10`, then `str w8`.
- `if (health_dead(...)) s->status = SIM_DEAD;` becomes `bl _health_dead`, then
  `cbz` (skip when not dead), then `mov` / `str` to set the status.

## Source down to binary

Start from the C line `s->events |= EV_HURT;` and show it had to become those three
instructions.

`|=` reads a value, changes it, and writes it back. In `arm64` the processor cannot
change memory in place; it must **load** the value into a register, change the
register, and **store** it back. That is exactly the `ldr` / `orr` / `str` trio:

- `ldr w8, [x20, #0xf60]` loads `s->events`. The field sits at a fixed distance into
  the `sim_t` struct, so the compiler reads it as "base plus `0xf60`."
- `orr w8, w8, #0x10` is the `|= EV_HURT` itself. `EV_HURT` is `16` in `sim.h`, and
  `16` is `0x10`, so "OR in the `0x10` bit" is `orr w8, w8, #0x10`.
- `str w8, [x20, #0xf60]` writes the result back to the same field.

You can confirm `EV_HURT` is `0x10` without guessing:

```sh
grep -n 'EV_HURT' src/sim.h
```

```text
60:  EV_HURT = 16,      // The player was hurt.
```

`16` in hexadecimal is `0x10`, the exact number in the instruction. The road from
source to binary is complete.

## Binary up to source

Now pretend you had only the instruction. Suppose you are reading a stripped copy
(Chapter 12) and all you see at some address is:

```text
orr    w8, w8, #0x10
```

How do you get back to the C? Three clues:

1. **The shape.** A lone `orr` with a small constant, wrapped by a `ldr` from a field
   and a `str` back to the same field, is a `|=` on a struct member. Reading,
   setting a bit, writing back is the fingerprint of `field |= CONSTANT`.
2. **The constant.** The bit is `0x10`, which is `16`. Search the headers for a name
   worth `16` in an event or flag list. `grep -rn '= 16' src/*.h` and the event
   enum in `sim.h` turns up `EV_HURT = 16`.
3. **The neighborhood.** The instruction sits right after a call to `health_damage`
   and right before a call to `health_dead`. A function that lowers health, marks an
   event, then checks for death is `player_hurt`. A quick `grep -rn 'EV_HURT' src`
   lands you on `player.c:108`, the exact line.

So the round trip closes: `s->events |= EV_HURT;` becomes `ldr` / `orr` / `str`, and
a bare `orr w8, w8, #0x10` leads back — by shape, by constant, by neighbors — to that
same line in `player.c`.

## Checkpoint

- You matched each C line in `player_hurt` to the instructions it became, reading
  the disassembly beside the source.
- Going down, you explained why `s->events |= EV_HURT;` must be a `ldr` / `orr` /
  `str` trio, and confirmed `EV_HURT` is `0x10` in `sim.h`.
- Going up, you recovered the C line from a bare `orr w8, w8, #0x10` using its shape,
  its constant, and its neighboring calls.

---

Back: [Chapter 19 - Patch a Branch](chapter-19-patch-a-branch.md)  
Next: [Chapter 21 - Why the Signature Matters](chapter-21-why-signing-matters.md)
