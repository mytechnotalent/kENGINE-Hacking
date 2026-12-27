# Chapter 10 - Records in the Program

> **Before you start:** [Chapter 09 - Finding the Data Tables](chapter-09-finding-the-tables.md)
>
> **Goal:** Work out the field offsets of the player and enemy records from the instructions that read them.
>
> **Files:** `target/src/sim.h`, `target/src/player.h`

A **record** is a group of fields kept together — a `struct` in C. The compiler
lays the fields out in order and gives each one a fixed **offset**: how many bytes
from the start of the record it sits. When the code reads a field, it reads "the
start of the record, plus that offset". So the offsets are written right into the
instructions, and you can read them back out. This chapter recovers the layout of
the player and of one enemy from the code that touches them.

## A field read is base plus offset

You saw this in Chapter 02. In `player_hurt`, the line that reads the difficulty is:

```text
add    x20, x0, #0x1b, lsl #12   ; x20 = s + 0x1b000   (x0 is 'sim_t *s')
ldrsw  x8, [x20, #0xf54]         ; x8 = s->skill
```

`ldrsw` loads a 32-bit value and sign-extends it (`skill` is an `int`). Its address
is `x20 + 0xf54`, and `x20` is `s + 0x1b000`, so `skill` lives `0x1bf54` bytes into
the `sim_t`. That number is enormous because `sim_t` holds the whole level — the map
comes first, then the player, then 320 entity slots. Such a big, build-specific
offset is **not** worth remembering. What matters is the method: an offset in a load
is a field's place in its record.

A few lines later the same function writes two more fields of `sim_t`:

```text
ldr    w8, [x20, #0xf60]         ; w8 = s->events
orr    w8, w8, #0x10             ; events |= EV_HURT   (0x10)
str    w8, [x20, #0xf60]         ; s->events = ...
...
mov    w8, #0x2                  ; SIM_DEAD = 2
str    w8, [x20, #0xf5c]         ; s->status = SIM_DEAD
```

So on this build `status` is at `0x1bf5c` and `events` at `0x1bf60`, right after
`skill` at `0x1bf54` — the same order they appear in `sim.h`. The outer offsets
change with the build; the **order** does not.

## The player record

The fields inside a small record have small, steady offsets. Here is `player_t` from
`sim.h`:

```c
typedef struct {
  Vector2 pos;     // 0x00  (two floats: x, y)
  float z;         // 0x08
  float vz;        // 0x0c
  float yaw;       // 0x10
  float pitch;     // 0x14
  health_t health; // 0x18  (hp 0x18, armor 0x1c, absorb 0x20)
  int ammo[3];     // 0x24
  bool owned[4];   // 0x30
  int weapon;      // 0x34
  bool keys[3];    // 0x38
  float cooldown;  // 0x3c
} player_t;
```

`health_t` (from `health.h`) is three floats, so `health.hp` sits at the start of
`health`, at `0x18` inside the player.

You can confirm the first part of this layout without any guessing, because the save
file lays the player out the same way. The PLYR chunk (Chapter 22) stores, in order,
`pos.x`, `pos.y`, `z`, `vz`, `yaw`, `pitch`, then `health.hp` at file offset
`0x2c`. The chunk's data begins at file offset `0x14`, so `health.hp` is
`0x2c - 0x14 = 0x18` bytes into the player. That matches the struct exactly.

The code agrees too. In `player_hurt`, the pointer handed to `health_damage` is the
start of `sim_t` plus `0x13d84` on this build, while the player record begins at
`0x13d6c`. The difference is `0x18` — `health` sits `0x18` into the player, the same
answer the save gave. Two different tools, one layout.

## One enemy record

An entity — an enemy, an item or a flying shot — is an `ent_t`. Chapter 08's
disassembly of `sim_tick` walked the array of them, and the loop shows the layout:

```text
add    x23, x22, #0x430          ; x23 -> first entity
mov    w24, #0x140               ; 320 slots to scan
...
ldr    w0, [x23]                 ; ent->kind        (offset 0x00)
bl     kind_is_enemy
...
ldrb   w8, [x23, #0x31]          ; ent->dead        (offset 0x31)
tbnz   w8, #0x0, ...
ldp    s0, s1, [x23, #0x4]       ; ent->pos.x, pos.y (offset 0x04)
...
add    x23, x23, #0x34           ; step to the next entity
```

Three offsets fall right out:

- `ldr w0, [x23]` reads `kind` at offset **0x00**.
- `ldp s0, s1, [x23, #0x4]` reads the two floats of `pos` at offset **0x04**.
- `ldrb w8, [x23, #0x31]` reads the `dead` flag at offset **0x31** (`ldrb` loads a
  single byte, the size of a `bool`).

And `add x23, x23, #0x34` tells you the **stride**: each `ent_t` is `0x34` (52)
bytes, so that is `sizeof(ent_t)`.

Now line those up with `ent_t` in `sim.h`:

```c
typedef struct {
  kind_t kind;  // 0x00  (an int)
  Vector2 pos;  // 0x04
  float z;      // 0x0c
  Vector3 vel;  // 0x10  (12 bytes)
  float hp;     // 0x1c
  float timer;  // 0x20
  float wind;   // 0x24
  float hurt;   // 0x28
  float damage; // 0x2c
  bool awake;   // 0x30
  bool dead;    // 0x31
} ent_t;
```

The fields total 50 bytes (`0x32`), and the compiler rounds the record up to a
multiple of 4 to keep the floats aligned, giving `0x34` — exactly the stride the
loop uses. `kind` at `0x00`, `pos` at `0x04` and `dead` at `0x31` match what you
read from the instructions. The ones the loop did not touch, like `hp` at `0x1c`,
you can trust from the struct now that the known offsets line up.

## Why this matters

Offsets are how you read a record you did not write. Even when a program keeps its
field names (this one does), the real proof is in the code: the number in a load is
the field's place. In Chapter 12 you redo this on a build with the names stripped
off, where the offsets are all you have.

## Checkpoint

- You can explain why `skill`'s offset is huge while `pos`'s offset is tiny, and why
  only the small ones are worth learning.
- You read `kind` at `0x00`, `pos` at `0x04`, `dead` at `0x31` and the `0x34`
  stride straight out of the `sim_tick` loop, and matched them to `ent_t`.
- You confirmed `health` sits at `0x18` inside the player two ways: from the save
  file and from `player_hurt`.

---

Back: [Chapter 09 - Finding the Data Tables](chapter-09-finding-the-tables.md)  
Next: [Chapter 11 - Strings as a Map](chapter-11-strings-as-a-map.md)
