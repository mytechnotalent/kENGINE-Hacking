# Chapter 14 - Watching Memory Change

> **Before you start:** [Chapter 13 - Your First Breakpoint](chapter-13-first-breakpoint.md)
>
> **Goal:** Find the player health in memory and watch it fall during the self-check run.
>
> **Files:** `target/src/health.h`, `lldb/`

The player's health is a number in memory. When the player is hit, that number
goes down. In this chapter you find where health lives, then watch it change while
the game plays itself. You work on the signed study copy from Chapter 13, never on
the real `kengine`.

## Where health lives

Health is not loose in memory. It sits inside a small record. Read `health.h`:

```c
#define HEALTH_MAX 100.0f
#define ARMOR_MAX  100.0f

typedef struct {
  float hp;     // Health left.
  float armor;  // Armor left.
  float absorb; // Fraction of damage armor takes, 0..1.
} health_t;
```

Three floats, one after another: `hp`, then `armor`, then `absorb`. Twelve bytes in
all. The player carries one of these as `s->player.health` (see `sim.h`), and the
player starts at `HEALTH_MAX`, which is `100`. So before the first hit, `hp` holds
the value `100.0`.

Health never climbs above `HEALTH_MAX`. Hold on to that fact: it is the rule a save
file has to obey in Chapter 26, and it is the reason a "9999 health" save is
refused.

## Stop where health changes

In Chapter 13 you stopped at `player_hurt` and read its two arguments. Do the same
here. `player_hurt` is the one place that lowers the player's health, so it is the
right spot to watch. Sign a study copy and set the breakpoint by name:

```sh
cd target
cp kengine study
codesign -f -s - study
lldb ./study
(lldb) breakpoint set --name player_hurt
(lldb) run --check
```

The program stops at the first hit. On the machine where this book was made, the
registers read:

```text
(lldb) register read x0 s0
      x0 = 0x00000001002970a4  study`sim
      s0 = 6
```

`x0` is the first argument, `sim_t *s` — a pointer to the whole game state. `s0` is
the `float damage`, here `6`. The address in `x0` is from one build and will be a
different number on your machine. That is fine. You never type the address; you read
it from the register and let the debugger hand it to you.

## Reading memory with "memory read"

A pointer is an address: it tells you *where* a value is, not what it is. To see the
value you read the memory at that address. lldb's command for that is `memory read`
(short name `x`). Its useful flags:

- `--size 4` — read four bytes at a time (a `float` is four bytes).
- `--format float` — show those four bytes as a floating-point number, not as hex.
- `--count 3` — how many values to show.

So `memory read --size 4 --format float --count 3 <address>` prints three floats in
a row. Point it at a `health_t` and you see `hp`, `armor` and `absorb`, in that
order, because that is how the struct is laid out in memory.

The address you want is `&s->player.health`. You could work out its offset inside
`sim_t` by hand, but there is an easier way that needs no number at all.
`player_hurt` calls `health_damage(&s->player.health, ...)`. The first argument of
that call is the address of the health record. So set a second breakpoint on
`health_damage` and read `x0` when it stops — that register *is* the address of
`hp`:

```sh
(lldb) breakpoint set --name health_damage
(lldb) continue
```

When it stops, `x0` holds `&...health`. Read the three floats there:

```sh
(lldb) memory read --size 4 --format float --count 3 $x0
```

The first number is the player's health right now, the second is armor, the third is
the absorb fraction. The exact numbers depend on where the run is, so read *your*
build's output rather than trusting one printed here. This is the heart of the
method: find a record by following a pointer the program already computed, then read
it as the type you know it is.

## Watching it fall

To see health drop, read it, let the program run to the next hit, and read it again:

```sh
(lldb) memory read --size 4 --format float --count 1 $x0   # before
(lldb) continue                                            # run to the next hit
(lldb) memory read --size 4 --format float --count 1 $x0   # after
```

Each pass through `player_hurt` calls `health_damage`, which takes the hit off `hp`.
Across the self-check run you watch the same four bytes go down, hit by hit, with
your own eyes.

lldb can do this for you without stopping at every hit. A *watchpoint* fires when a
chosen piece of memory changes:

```sh
(lldb) watchpoint set expression --size 4 -- $x0
```

Now `continue` runs until `hp` is written, then stops and shows the old and new
values. That is the cleanest way to answer "what changed my health, and when?"

## Why this is a study tool, not a cheat

Reading and watching memory on your own build teaches you how the game stores its
state. It changes nothing: `memory read` and a watchpoint only look. Keeping health
from falling would mean defeating the game's own logic, and the point of this book is
the opposite — to understand that logic well enough to make it stronger. Everything
here happens on your throwaway `study` copy.

## Checkpoint

- You can name the three floats in `health_t` and say which one is the player's life.
- You can stop at `player_hurt`, read `x0` and `s0`, and explain what each one holds.
- You can read the health record with `memory read` and watch `hp` fall across hits.

---

Back: [Chapter 13 - Your First Breakpoint](chapter-13-first-breakpoint.md)  
Next: [Chapter 15 - The Random Number Generator](chapter-15-the-rng.md)
