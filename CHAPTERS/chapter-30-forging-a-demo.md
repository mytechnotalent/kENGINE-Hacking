# Chapter 30 - Forging a Demo

> **Before you start:** [Chapter 29 - The Demo Format](chapter-29-the-demo-format.md)
>
> **Goal:** Change one recorded command and watch the end checksum refuse it, then reason about why replay integrity holds.
>
> **Files:** `target/src/demo.c`

Chapter 29 showed that a demo records every command and ends with a checksum of the
final game state. This chapter reasons about what happens when a forger changes one
of those commands. There may be no demo file on hand to try it, so this chapter
works entirely from `demo.c` and `demofile.c`. The point is not a recipe; it is why
the format defends itself.

## Three guards, not one

A demo file passes three checks before the game trusts it, and a forged command runs
into them one after another.

**The file checksum.** `demo_load` reads the whole file and compares its last four
bytes to a CRC of the rest, exactly like a save:

```c
demo_state_t demo_load(demo_t *d, const char *path) {
  size_t n = 0;
  if (!slurp(path, &n))
    return DEMO_MISSING;
  return intact(n) ? decode(d, n - 4) : DEMO_DAMAGED;
}
```

Flip one byte in a recorded command and leave the checksum alone, and `intact`
fails. The demo is `DEMO_DAMAGED` before a single command is read. This is the same
accident-catching checksum from Chapter 23, and a forger clears it the same way,
by recomputing it.

**The per-command sanity check.** Suppose the forger fixes the file checksum.
`decode` then calls `sane_commands`, which replays the stored commands once and runs
`sane_command` on each:

```c
static bool sane_commands(demo_t *d) {
  bool ok = true;
  demo_rewind(d);
  for (cmd_t c; ok && d->step < d->head.steps;)
    ok = demo_next(d, &c) && sane_command(&c);
  return ok && d->pos == d->size;
}
```

A command that asks to move faster than a body can move, or to select a weapon that
does not exist, is out of bounds and the demo is refused. So a forged command has to
stay inside the same limits an honest command obeys.

**The end checksum.** This is the guard a save does not have. Say the forged command
is in range, so it clears the first two guards: the file loads. Now the game
replays it. `head.end` is the checksum of the exact final state the original play
produced. After the replay, `demo_same` recomputes that checksum from the state the
replay actually reached:

```c
bool demo_same(const demo_t *d, const sim_t *s) {
  return d->step == d->head.steps && d->head.end == save_sum(s);
}
```

## Why one changed command cannot hide

Change any command that matters, and the replay plays out differently from the step
you changed onward. A shot that used to land now misses; an enemy that used to die
now lives; a door reached a moment later changes everything downstream. The final
state is no longer the recorded one, so `save_sum(s)` no longer equals `head.end`,
and `demo_same` returns false.

The forger is now stuck. To make the end checksum match again, they would have to
know a different sequence of commands that lands on the very same final state, down
to the last bit of every position, every timer and every counter. For anything but a
command that changes nothing, that is as hard as playing the level to that exact
state for real. The checksum does not have to understand the game; it only has to be
recomputed by replaying, and the replay is the game.

## What this proves, and what it does not

Replay integrity proves the recorded commands really do lead to the claimed outcome.
It cannot prove a human, rather than a bot, produced the commands, and it cannot stop
someone from recording a genuine but boring run. What it does stop is editing a real
run into a better one: the moment you touch a command, the ending no longer matches,
and the demo is no longer the thing it claims to be. This is the strength a save
lacks, and the reason a demo, not a save, is the honest record of how a level was
played.

## Checkpoint

- You can name the three guards a forged demo runs into and the order `demo_load`
  applies the first two.
- You can explain why a changed command makes `save_sum(s)` differ from `head.end`
  and why `demo_same` then refuses the demo.
- You can say what replay integrity proves about a demo and what it does not.

---

Back: [Chapter 29 - The Demo Format](chapter-29-the-demo-format.md)  
Next: [Chapter 31 - Map Packs and Paths](chapter-31-map-packs-and-paths.md)
