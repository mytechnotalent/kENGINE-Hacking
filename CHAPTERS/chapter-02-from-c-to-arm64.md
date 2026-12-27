# Chapter 02 - From C to arm64

> **Before you start:** [Chapter 01 - What Reverse Engineering Is](chapter-01-what-is-reverse-engineering.md)
>
> **Goal:** Watch one kENGINE function become arm64 instructions, and learn to read a prologue, a call and a return.
>
> **Files:** `target/src/player.c`, `target/src/sim.h`

A compiler turns your C into instructions for the processor. To read a compiled
program you need to read those instructions. This chapter takes one small kENGINE
function and looks at the `arm64` it became.

## One function

In `player.c`, when the player is hit, `player_hurt` lowers health and remembers
that it happened. Here is the shape of it (your source):

```c
void player_hurt(sim_t *s, float damage) {
  health_damage(&s->player.health, damage * SKILL_DAMAGE[s->skill]);
  s->events |= EV_HURT;
  if (health_dead(&s->player.health))
    s->status = SIM_DEAD;
}
```

## The same function as instructions

Ask lldb to disassemble it (you will learn the commands in Chapter 13). On the build
this book was made on, the start looks like this:

```text
kengine`player_hurt:
    stp    x22, x21, [sp, #-0x30]!     ; make room on the stack, save registers
    stp    x20, x19, [sp, #0x10]
    stp    x29, x30, [sp, #0x20]       ; save the frame pointer and return address
    add    x29, sp, #0x20
    mov    x19, x0                     ; x0 is the first argument: sim_t *s
    ...
    ldrsw  x8, [x20, #0xf54]           ; load s->skill
    adrp   x9, SKILL_DAMAGE
    add    x9, x9, #0xf40
    ldr    s1, [x9, x8, lsl #2]        ; SKILL_DAMAGE[skill]
    fmul   s0, s0, s1                  ; damage * SKILL_DAMAGE[skill]  (s0 is 'damage')
    bl     health_damage               ; call health_damage(...)
    ...
    orr    w8, w8, #0x10               ; s->events |= EV_HURT   (EV_HURT is 0x10)
    ...
    ret
```

## Reading it

You do not need to know every instruction yet. Notice the shape:

- **The prologue.** `stp` ("store pair") saves registers onto the stack, and
  `add x29, sp, ...` sets up the frame. Almost every function starts like this.
- **Arguments arrive in registers.** The first argument, `sim_t *s`, is in `x0`;
  the `float amount` is in `s0`. The function copies `x0` into `x19` to keep it.
- **A field read is a load with an offset.** `ldrsw x8, [x20, #0xf54]` reads
  `s->skill` — the compiler worked out that `skill` sits `0xf54` bytes into the
  big `sim_t`. Chapter 10 is all about these offsets.
- **A table read is base plus index.** `SKILL_DAMAGE[skill]` becomes "address of
  the table, plus `skill` times four" (`lsl #2` is "multiply by 4", the size of a
  `float`).
- **A call is `bl`** ("branch with link"). `bl health_damage` runs that function
  and remembers where to come back.
- **`|= EV_HURT` is `orr`.** The line `s->events |= EV_HURT` becomes
  `orr w8, w8, #0x10`, because `EV_HURT` is `0x10` in `sim.h`. Remember this one:
  it is the exact instruction the final challenge turns off.
- **`ret`** returns, using the address saved in the prologue.

## Why this matters

Every C idea has a shape in the instructions. A field becomes a load with an offset.
A table lookup becomes base-plus-scaled-index. A condition becomes a compare and a
branch. Once you see the shapes, reading a program you did not write — or one that
has lost its names — becomes finding those shapes.

## Checkpoint

- You can point at the prologue, the first argument in `x0`, and the `ret`.
- You can match `fmul s0, s0, s1` to `amount * SKILL_DAMAGE[skill]`.
- You know that `s->events |= EV_HURT` is `orr w8, w8, #0x10`.

---

Back: [Chapter 01 - What Reverse Engineering Is](chapter-01-what-is-reverse-engineering.md)  
Next: [Chapter 03 - The Mach-O File](chapter-03-the-mach-o-file.md)
