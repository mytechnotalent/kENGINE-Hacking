# Chapter 08 - Reading the Simulation

> **Before you start:** [Chapter 07 - Opening the Program in Ghidra](chapter-07-opening-in-ghidra.md)
>
> **Goal:** Read sim_tick, the heart of the game, in the disassembler and match it to your own sim.c.
>
> **Files:** `target/src/sim.c`, `target/src/sim.h`

`sim_tick` is the heart of the game. One call to it moves the whole level forward
by one small step: the doors, the player, the items, the weapons, the enemies and
the flying shots, in that order. This chapter reads `sim_tick` in the disassembler
and lays it next to your own `sim.c`, so you can see the loop that makes the game
run the same way every time.

## The source

Open `target/src/sim.c`. The function itself is short:

```c
void sim_tick(sim_t *s, const cmd_t *c) {
  s->events = 0;
  if (s->status == SIM_PLAYING)
    prof_begin("step"), act(s, c), prof_end();
}
```

It clears the **events** for this step, and if the level is still playing, it wraps
one call to `act` in a profiler zone named `"step"`. All the real work is in
`act`, a `static` helper right above it:

```c
static void act(sim_t *s, const cmd_t *c) {
  Vector2 before = s->player.pos;
  prof_begin("doors"),   tick_world(s);
  prof_next("player"),   player_tick(s, c), lines_walk(s, before);
  prof_next("items"),    item_tick(s);
  prof_next("weapons"),  arms_tick(s, c);
  prof_next("enemies"),  enemy_tick(s);
  prof_next("shots"),    shot_tick(s);
  prof_end();
}
```

A `static` function has no name outside its own file, so the compiler is free to
fold `act` straight into `sim_tick`. That is exactly what it did, as you are about
to see.

## Read it with lldb

Sign a study copy (Chapter 13 explains why), then ask lldb to disassemble the
function by name:

```sh
cd target
cp kengine study
codesign -f -s - study
lldb -b -o 'disassemble --name sim_tick' ./study
```

The output is long, because `act` was folded in. Here is the top and the run of
calls in the middle, on the machine where this book was made (addresses will differ
on yours):

```text
study`sim_tick:
    sub    sp, sp, #0xf0                 ; make a stack frame
    stp    d11, d10, [sp, #0x90]         ; save registers (prologue)
    ...
    add    x29, sp, #0xe0
    add    x8, x0, #0x1b, lsl #12        ; x0 is 'sim_t *s'
    add    x21, x8, #0xf58
    str    wzr, [x21, #0x8]              ; s->events = 0
    ldr    w8, [x21, #0x4]               ; w8 = s->status
    cbnz   w8, 0x10000f480               ; if status != SIM_PLAYING(0), skip to end
    ...
    add    x0, x0, #0x698               ; "doors"
    bl     prof_begin
    ...
    bl     level_mark
    ...
    bl     mover_tick                    ; tick_world: doors and lifts
    ...
    add    x0, x0, #0x69e               ; "player"
    bl     prof_next
    bl     player_tick
    bl     lines_walk
    add    x0, x0, #0x405               ; "items"
    bl     prof_next
    bl     item_tick
    add    x0, x0, #0x6a5               ; "weapons"
    bl     prof_next
    bl     arms_tick
    add    x0, x0, #0x6ad               ; "enemies"
    bl     prof_next
    bl     enemy_tick
    add    x0, x0, #0x6b5               ; "shots"
    bl     prof_next
    bl     shot_tick
    bl     prof_end
    ...
    ret
```

## Matching it to the source

Read the two side by side and every line of `act` is there, in order:

- `str wzr, [x21, #0x8]` writes a zero into `s->events`. `wzr` is the
  "zero register", a handy source of the value 0.
- `ldr w8, [x21, #0x4]` loads `s->status`, and `cbnz w8, ...` ("compare and
  branch if not zero") jumps to the end when the status is not `SIM_PLAYING`.
  `SIM_PLAYING` is the first value of its enum in `sim.h`, so it is **0**. A dead
  or finished level does no work — exactly what the `if` says.
- Each `bl prof_next` is handed the address of a short string — `"doors"`,
  `"player"`, `"items"`, `"weapons"`, `"enemies"`, `"shots"` — the same zone
  names as the source, in the same order.
- Between those markers are the calls that do the work: `mover_tick` for the doors
  and lifts, then `player_tick`, `item_tick`, `arms_tick`, `enemy_tick` and
  `shot_tick`. The compiler kept lldb's names because this copy has symbols.

If you cannot reproduce this exact text, read the same function in Ghidra instead:
filter the Symbol Tree for `sim_tick` and read the Decompiler view, which shows the
same calls in the same order.

## The fixed-step loop

Why does `sim_tick` move the game by a fixed amount, not by "how much time passed"?
Look in `sim.h`:

```c
// Seconds of one simulation step: 60 steps per second.
#define SIM_DT (1.0f / 60.0f)
```

Every call to `sim_tick` advances the world by `SIM_DT` — one sixtieth of a
second — no more, no less. The main loop from Chapter 07 calls `sim_tick` a steady
60 times a second. This is a **fixed-step** loop. The step never changes size, so
the same input always produces the same result.

That is the whole reason this book is possible. The self-check from Chapter 00
drives `sim_tick` with a recorded set of inputs and no real clock, so level 1
always takes the same number of steps:

```sh
./kengine --check
```

```text
level 1, skill 1: 1728 steps, 8 kills, 100 health
```

`1728` steps is `1728` calls to `sim_tick`. Change one number the simulation reads
and that count changes, which is how later chapters measure the effect of an edit.

## Checkpoint

- You disassembled `sim_tick` by name and found the folded-in `act` inside it.
- You matched the `prof_next` zone names and the subsystem calls to the order in
  `sim.c`.
- You can explain what a fixed step (`SIM_DT = 1/60`) is and why it makes
  `--check` give the same step count every run.

---

Back: [Chapter 07 - Opening the Program in Ghidra](chapter-07-opening-in-ghidra.md)  
Next: [Chapter 09 - Finding the Data Tables](chapter-09-finding-the-tables.md)
