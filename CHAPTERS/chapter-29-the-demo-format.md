# Chapter 29 - The Demo Format

> **Before you start:** [Chapter 28 - Save Migration](chapter-28-save-migration.md)
>
> **Goal:** Read demo.c: the header, the recorded commands, and the end checksum that ties a demo to one outcome.
>
> **Files:** `target/src/demo.c`, `target/src/demo.h`

A save is a snapshot of one moment. A demo is different: it records a whole level
being played, command by command, so the game can replay it later. That makes a demo
a chain of actions, not a single result, and it is checked in a way a save cannot
be. This chapter reads `demo.c` and `demo.h` to see the header, the recorded
commands, and the end checksum that ties a demo to one outcome.

## The header

Every demo begins with a `demo_head_t`. It records where the level came from and,
at the end, a single number that stands for how it finished:

```c
typedef struct {
  char game[DEMO_NAME];     // Version of the game, such as "1.1.0".
  char campaign[DEMO_NAME]; // Short name of the campaign, "" for the main one.
  uint32_t map;             // Checksum of the map file.
  int level;                // Level in the campaign, from 0.
  int skill;                // Difficulty.
  bool carrying;            // Whether the player brought something along.
  player_t carry;           // What sim_carry hands over.
  int steps;                // Number of commands.
  uint32_t end;             // Checksum of the simulation after the last one.
} demo_head_t;
```

The `game`, `campaign` and `map` fields pin the demo to one build, one campaign and
one map. If any of them differ when the demo is played, there is no point replaying
it, and `demo_enter` says so. The two fields that matter most for this part of the
book are `steps`, the number of commands, and `end`, the subject of the last section.

## The recorded commands

A command is what the player asked for in one step: move forward, strafe, turn,
tilt, fire, use, switch weapon. Rather than store all of that every step, the demo
stores only what changed. `to_bits` packs the buttons and a one-bit flag for each of
the four analog numbers into a 16-bit word, setting a bit only when that number is
different from the step before:

```c
static uint16_t to_bits(cmd_t *now, cmd_t *last) {
  float *a[4], *b[4];
  int bits = now->weapon << WEAPON_SHIFT;
  numbers(now, a), numbers(last, b);
  for (int i = 0; i < 4; ++i)
    bits |= (memcmp(a[i], b[i], sizeof(float)) != 0) << i;
  return (uint16_t)(bits | (now->fire ? FIRE : 0) | (now->use ? USE : 0));
}
```

`io_command` writes those 16 bits, then writes only the analog numbers whose bit is
set. On replay it does the reverse: it reads the bits, rebuilds the command from the
step before with `from_bits`, and reads back only the numbers that changed. Because
the reader runs the same `numbers` order as the writer, it can never disagree about
which bytes mean what. A level of thousands of steps shrinks to a few bytes per step.

## The end checksum

Here is the field that makes a demo more than a recording. When the demo is saved,
`demo_save` (in `demofile.c`) sets `head.end` to the checksum of the whole
simulation after the last command:

```c
d->head.end = save_sum(s);
```

`save_sum` is the same CRC machinery from Chapter 23, run over a full serialization
of the simulation. So `end` is a fingerprint of the exact game state the recorded
play led to. After a replay, `demo_same` compares the fingerprint of the replayed
state against the stored one:

```c
bool demo_same(const demo_t *d, const sim_t *s) {
  return d->step == d->head.steps && d->head.end == save_sum(s);
}
```

The demo is only accepted as genuine if it ran to the last step and the final state
matches, to the bit. Chapter 30 uses this to show why one changed command breaks the
whole file.

## The reasons a demo is refused

Loading a demo is not one yes-or-no answer. `demo_state_t` lists every way it can go
wrong, and each has a sentence for the player:

```c
typedef enum {
  DEMO_OK,      // It can.
  DEMO_MISSING, // There is no file.
  DEMO_DAMAGED, // The file is not complete, or was changed.
  DEMO_OLD,     // The file has another format.
  DEMO_GAME,    // It was recorded with another version of the game.
  DEMO_LEVEL,   // The level is not installed.
  DEMO_MAP,     // The map is not the same.
} demo_state_t;
```

`demo_load` checks the file checksum first, so a damaged or edited file is caught as
`DEMO_DAMAGED` before anything else. `demo_enter` then checks the game version, the
campaign and the map, each with its own reason. Only a demo that clears all of them
is replayed, and only a replay that ends at `head.end` is treated as real.

## Checkpoint

- You can name the fields of `demo_head_t` and say which ones pin a demo to one
  build, campaign and map.
- You can explain how a command is stored as 16 bits plus only the numbers that
  changed, and why the reader cannot misread it.
- You can say what `head.end` is, how `demo_same` uses it, and list the reasons in
  `demo_state_t` a demo can be refused.

---

Back: [Chapter 28 - Save Migration](chapter-28-save-migration.md)  
Next: [Chapter 30 - Forging a Demo](chapter-30-forging-a-demo.md)
