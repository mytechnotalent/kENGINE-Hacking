# Chapter 17 - Mapping the Enemies

> **Before you start:** [Chapter 16 - Following a Shot](chapter-16-following-a-shot.md)
>
> **Goal:** Walk the array of live enemies in memory and read each one.
>
> **Files:** `target/src/sim.h`, `target/src/enemy.c`

Every enemy, item and projectile in a level lives in one array. If you can find that
array in memory and walk it, you can read the whole cast of a level at once — where
each enemy stands, how much health it has left, and whether it is awake. This chapter
reads that array on your own `study` copy, one slot at a time.

## One array for everything

Read `sim.h`. The simulation holds a fixed-size array of things:

```c
#define ENT_MAX 320

typedef struct {
  kind_t kind;  // What it is, K_NONE when the slot is free.
  Vector2 pos;  // Center on the map.
  float z;      // Height of the feet.
  Vector3 vel;  // Velocity of a projectile, y is height.
  float hp;     // Health left.
  float timer;  // Seconds until the next attack.
  float wind;   // Seconds left before a prepared attack lands.
  float hurt;   // Seconds left of the pain flash.
  float damage; // Damage carried by a projectile.
  bool awake;   // Has noticed the player.
  bool dead;    // A body on the floor.
} ent_t;

typedef struct {
  level_t level;        // Map and moving sectors.
  player_t player;      // The player.
  ent_t ents[ENT_MAX];  // Enemies, items and projectiles.
  ...
} sim_t;
```

So `sim->ents` is `320` records sitting back to back. The first field of each record
is `kind`. When `kind` is `K_NONE` (which is `0`, the first value of the `kind_t`
enum in `defs.h`) the slot is empty. Any other value means the slot holds something.

## What counts as a live enemy

Not every used slot is an enemy — some are items, some are flying rockets. The game's
own rule is in `shot.c`:

```c
static bool living(const ent_t *e) {
  return kind_is_enemy(e->kind) && !e->dead;
}
```

An enemy is a slot whose `kind` is one of the enemy kinds (`K_GRUNT` through `K_BOSS`
in `defs.h`) and whose `dead` flag is still false. `shot.c` walks the array exactly
this way to find a target:

```c
for (int i = 0; i < ENT_MAX; ++i)
  if (living(&s->ents[i]) && ...)
```

You are going to do the same walk, by hand, in the debugger.

## Find the array in memory

Start the signed `study` copy and stop where you already know `x0` points at the
simulation — `player_hurt`, from Chapter 13:

```sh
lldb ./study
(lldb) breakpoint set --name player_hurt
(lldb) run --check
(lldb) register read x0
```

`x0` is `sim_t *s`. The array `ents` lives at a fixed offset inside `sim_t`, right
after `level` and `player`. Do not guess or memorize that offset — it is
build-specific. Let the debugger compute the address for you from the names it still
knows in this signed copy:

```sh
(lldb) expression -- &((sim_t *)$x0)->ents[0]
(lldb) print sizeof(ent_t)
```

The first line gives the address of slot `0`. The second gives the size of one
`ent_t` in bytes. Every later slot is that many bytes after the one before it:
`ents[i]` is at `&ents[0] + i * sizeof(ent_t)`. That relationship never changes, even
though the numbers do from build to build.

## Walk the live enemies

With the base address and the slot size, read a slot's `kind` and `hp` to see what is
there. Because the debugger still has the type, the simplest read asks for the whole
record by name:

```sh
(lldb) print ((sim_t *)$x0)->ents[0]
```

That prints the struct with its field names, so you can see `kind`, `pos`, `hp`,
`awake` and `dead` at once. Step through the slots and you read the level's cast one
enemy at a time:

```sh
(lldb) print ((sim_t *)$x0)->ents[1]
(lldb) print ((sim_t *)$x0)->ents[2]
```

To do it without the type — the way you would on a stripped build with no names —
read raw bytes with `memory read` from the base address, in steps of `sizeof(ent_t)`,
and pick the `kind` (first four bytes) and `hp` out of each record by their offsets.
That is the same skill as Chapter 14, now applied to an array instead of a single
record. The concrete values belong to your run, so read them off *your* build.

A short lldb script can sweep all `320` slots and print the ones whose `kind` is an
enemy and whose `dead` is false — the live enemies. That matches the `living` test
above, and the count should line up with the kills and the remaining enemies the
self-check reports (`8 kills` on level 1 at skill 1, on the machine where this book
was made).

## Why read the whole array

Walking the array shows that a level's state is not scattered magic — it is `320`
plain records in a row, each one readable with the offsets you have been learning.
Reading them on your own build teaches you how the game keeps its world, and it
changes nothing: `print` and `memory read` only look. That picture of "where the
state really is" is what every later chapter builds on when it asks whether the
game's own rules about that state are strong enough.

## Checkpoint

- You can say how many slots `ents` has, and how the game marks a slot free
  (`kind == K_NONE`).
- You can find `&ents[0]` and `sizeof(ent_t)` in the debugger and compute the address
  of any slot.
- You can walk the array and read each live enemy's `kind` and `hp`, matching the
  `living` test from `shot.c`.

---

Back: [Chapter 16 - Following a Shot](chapter-16-following-a-shot.md)  
Next: [Chapter 18 - Change a Constant](chapter-18-change-a-constant.md)
