# Chapter 27 - Passing Every Rule

> **Before you start:** [Chapter 26 - The Sanity Rules](chapter-26-the-sanity-rules.md)
>
> **Goal:** Forge a save that passes every rule, and reason about what sanity checking can and cannot prove.
>
> **Files:** `target/src/sane.c`

Chapter 26 forged a save that passed the checksum and still failed one of the sanity
rules. This chapter reads every rule in `sane.c` at once and asks the harder
question: if a forger obeys all of them, what is left? The answer tells you exactly
what a sanity check can prove, and what it cannot.

## Every rule in one place

`sane.c` keeps the rules in a table. Each rule is a small function that returns true
when the state is fine, with a short line of text for when it is not:

```c
static const rule_t RULES[] = {
    {"the player has what nobody can have", player_right},
    {"the player is dead", player_lives},
    {"the player falls or waits too long", player_calm},
    {"the player is in a wall", player_open},
    {"a thing cannot exist", things_right},
    {"an enemy is half dead or in a wall", enemies_right},
    {"a sector is not in its place", sectors_right},
    {"the player is squeezed", player_room},
    {"the counters do not add up", counts_right}};
```

`sane_level` runs them in order and returns the first line that fails, or NULL when
all of them hold. Read as a group, they fall into three kinds:

- **Bounds.** `player_right`, `player_lives` and `player_calm` keep health, armor,
  ammunition, fall speed, view angles and timers inside the limits the engine can
  produce. Health, for example, may not pass `HEALTH_MAX`, which is 100.
- **Place.** `player_open`, `player_room`, `things_right`, `enemies_right` and
  `sectors_right` keep every body on the map, out of walls, with room overhead, and
  keep moving sectors somewhere between their resting height and their goal.
- **Bookkeeping.** `counts_right` makes the counters agree with what is on the map:
  the kills plus the enemies still alive must equal the enemy total, and the items
  taken plus the items still on the floor must equal the item total.

## Forge a save that breaks no rule

A forger who respects all three kinds can still build a convenient state. Think of a
save with health at 100 (the maximum, not above it), armor at the maximum, every
ammunition count at its own `AMMO_MAX`, every weapon owned, the player standing in
open space with room overhead, and the counters set to agree with the enemies and
items actually present. Nothing there is out of bounds. Nothing is in a wall.
Nothing is miscounted. `sane_level` returns NULL, and the game loads it.

That is not a hole in the rules. It is the point of them. Each value in that save is
one the game itself can reach in honest play. The rules do not ask how you got here;
they ask only whether here is a place the engine can be.

## What a sanity check can and cannot prove

A sanity check proves the state is **internally consistent and within limits**. It
proves the numbers describe a situation the engine could hold in memory: no infinite
speed, no body inside a wall, no count that adds up wrong.

A sanity check cannot prove the state was **actually reached by playing**. It sees a
photograph, not the game that led to it. Two saves with the exact same bytes are the
same to `sane_level`, whether one came from an hour of play and the other from
`ksave.py`. There is no rule that could tell them apart, because there is nothing in
a single snapshot that records the path taken to it.

This is the deep lesson of save editing. For a file that stores only a result, the
best a checker can do is bound the result. To prove the path, you need to store the
path, and check by replaying it. That is exactly what a demo does, and Chapter 29
picks up there.

## Checkpoint

- You can sort the nine rules of `sane.c` into bounds, place and bookkeeping, and
  give an example of each.
- You can describe a save that breaks no rule yet never came from play, and say why
  the checker accepts it.
- You can state in one sentence the difference between proving a state is possible
  and proving it actually happened.

---

Back: [Chapter 26 - The Sanity Rules](chapter-26-the-sanity-rules.md)  
Next: [Chapter 28 - Save Migration](chapter-28-save-migration.md)
