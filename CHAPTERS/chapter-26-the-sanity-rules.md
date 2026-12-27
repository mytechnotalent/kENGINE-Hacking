# Chapter 26 - The Sanity Rules

> **Before you start:** [Chapter 25 - Editing a Save](chapter-25-editing-a-save.md)
>
> **Goal:** Read sane.c and see why a save that is only checksum-correct can still be refused, by forging one that passes the checksum but fails a rule.
>
> **Files:** `target/src/sane.c`, `target/src/savegame.c`, `tools/ksave.py`

A matching checksum only proves a file was not damaged. It says nothing about
whether the numbers inside make sense. kENGINE knows this, so after the checksum
passes it runs a second set of checks: the **sanity rules**. This chapter is the
heart of the course, because it is where "I can edit the file" meets "the game still
will not take it."

## Two gates, not one

When the game loads a save it asks two separate questions:

1. **Is the file intact?** The checksum from Chapter 23. Fail here and the game says
   *"This save is damaged."*
2. **Could this state have come from playing?** The sanity rules in `sane.c`. Fail
   here and the game says *"This save cannot come from the game."*

Edit a value without fixing the checksum and you fail gate 1. Fix the checksum and
you clear gate 1 — but gate 2 is still waiting.

## The rules

`sane.c` keeps a table of rules, each a short function that returns true when the
state is fine. These are their names:

```text
the player has what nobody can have      an enemy is half dead or in a wall
the player is dead                       a sector is not in its place
the player falls or waits too long       the player is squeezed
the player is in a wall                  the counters do not add up
a thing cannot exist
```

The first one, `player_right`, calls `sane_player`, which bounds the player's
health, armor and ammunition to what the game can actually produce. Health above the
maximum is impossible, so a save that claims it is refused — even with a perfect
checksum.

## See it happen

Make a real save and read it with `ksave.py`:

```sh
python3 ../tools/ksave.py show real.sav
```

```text
magic   KENG
version 2  flags 0  chunks 5
chunk 0 PLYR  size 127
  health.hp      @0x2c  100
  ...
checksum a24646fd (ok)
```

Now forge two versions. `setf` writes the value **and fixes the checksum**, so both
clear gate 1:

```sh
python3 ../tools/ksave.py setf real.sav 0x2c 9999 impossible.sav
python3 ../tools/ksave.py setf real.sav 0x2c 75   legal.sav
```

A small loader (the book builds one from the game's own `save_read`) reports what
the game decides:

```text
real.sav        ACCEPTED
impossible.sav  REFUSED: This save cannot come from the game
legal.sav       ACCEPTED
```

There it is. `impossible.sav` has a **correct checksum** and is still refused,
because 9999 health is something no play could produce. `legal.sav` sets health to
a value the game could reach, so it loads.

## Why this is the important lesson

A checksum defends against the disk and the network. The sanity rules defend against
**you** — against a file that is well-formed but describes a state the game's own
logic can never create. For a save file, the game's rules *are* the specification of
"a real save." Reading `sane.c` tells you exactly where the edges are, and Chapter
27 asks the next question: can you forge a save that is impossible to catch because
it breaks no rule at all?

## Checkpoint

- You can name the two gates a save passes and the message each one prints on
  failure.
- You forged a checksum-correct save that the game still refused, and said why.
- You forged a checksum-correct save that the game accepted, and said why.

---

Back: [Chapter 25 - Editing a Save](chapter-25-editing-a-save.md)  
Next: [Chapter 27 - Passing Every Rule](chapter-27-passing-every-rule.md)
