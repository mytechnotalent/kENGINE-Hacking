# Chapter 34 - Writing a Better Check

> **Before you start:** [Chapter 33 - Hardened Runtime](chapter-33-hardened-runtime.md)
>
> **Goal:** Add one new sanity rule to your own sane.c that closes a gap you found, and test it.
>
> **Files:** `target/src/sane.c`

Every chapter so far has read the program to find where it is loose. This one
writes the program to make it tight. You will find a real gap in `sane.c`, forge a
save that slips through it, then add one rule of your own that closes the gap —
rebuild, and prove it catches the save while real saves still load.

## A gap in the rules

Look again at `player_calm` in `sane.c`. It bounds the view **pitch** — how far up
or down the player looks:

```c
fabsf(p->pitch) < PI / 2.0f
```

`PI / 2` is about `1.5708` radians, straight up or down. But the game itself never
lets pitch reach that. In `player.c`, `look()` clamps it to a tighter limit:

```c
#define PITCH_MAX 1.2f
...
p->pitch = Clamp(p->pitch + c->tilt, -PITCH_MAX, PITCH_MAX);
```

So play can only produce a pitch between `-1.2` and `1.2`. A save that claims
`1.5` is impossible — yet `1.5` is less than `PI / 2`, so the rule accepts it. The
rule's bound is **looser than the game's own limit**, and an edited file can hide in
the space between them.

## Show the gap

Forge a save with that impossible pitch. Pitch is at offset `0x28`, and `setf`
fixes the checksum so the file clears the first gate:

```sh
cd target
python3 ../tools/ksave.py setf real.sav 0x28 1.5 pitch.sav
python3 ../tools/ksave.py setf real.sav 0x28 1.0 legal.sav
```

To ask the game what it thinks of a save, put it in save slot 1 and run `--saves`,
which reads every slot. The slots live in your user folder; point `HOME` at a
scratch folder so you never touch your real saves:

```sh
H=/tmp/kh
mkdir -p "$H/Library/Application Support/kENGINE"
cp pitch.sav "$H/Library/Application Support/kENGINE/slot1.sav"
HOME=$H ./kengine --saves
```

```text
slot 1: The Gatehouse, 0 steps, 0 kills
slot 2: This slot is empty
slot 3: This slot is empty
```

"The Gatehouse, ..." means slot 1 **loaded** — the impossible pitch slipped
through. (A refused save prints a reason instead, which you are about to see.)

## Write the rule

Open your own `target/src/sane.c`. Add a limit that matches the game's clamp, next
to the other limits near the top:

```c
// Farthest the game tips the view up or down, from PITCH_MAX in player.c.
#define LOOK_LIMIT 1.2f
```

Add a rule function. Its shape is the same as the rules already there — a small
`static` function that returns `true` when the state is fine:

```c
static bool player_look(const sim_t *s) {
  return fabsf(s->player.pitch) <= LOOK_LIMIT;
}
```

Then add it to the `RULES` table so `sane_level` runs it, with text that names what
is wrong when it breaks:

```c
{"the player looks too far up or down", player_look},
```

Rebuild:

```sh
make
```

## Prove it

First, your rule did not change how the game plays — `./kengine --check` still ends
with `23826` steps. Now read the slots again, trying each save in slot 1:

```text
pitch.sav   slot 1: This save cannot come from the game
legal.sav   slot 1: The Gatehouse, 0 steps, 0 kills
real.sav    slot 1: The Gatehouse, 0 steps, 0 kills
```

The impossible pitch is now **refused**. A legal pitch of `1.0` and a real save
still **load**. You closed the gap without breaking a real game, and without
changing the deterministic self-check.

## Why this is the heart of the course

Taking a program apart teaches you where it is weak. Putting a rule back teaches you
to make it strong. A good check matches the game's **own** limit — not a looser
bound that an edited file can slip inside. You found that looser bound by reading,
and you fixed it by writing. That is the whole craft: understand a program well
enough to make it better.

## Checkpoint

- You can name a value the old rules bound more loosely than the game itself does.
- You forged a save that passes the old rules but cannot come from play, and showed
  the game loads it.
- You added one rule to your `sane.c`, rebuilt, and showed the same save is now
  refused while real saves still load and `--check` is unchanged.

---

Back: [Chapter 33 - Hardened Runtime](chapter-33-hardened-runtime.md)  
Next: [Chapter 35 - The Threat Model](chapter-35-threat-model.md)
