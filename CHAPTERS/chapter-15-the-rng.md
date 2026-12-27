# Chapter 15 - The Random Number Generator

> **Before you start:** [Chapter 14 - Watching Memory Change](chapter-14-watching-memory.md)
>
> **Goal:** Read rng.c, predict the next value in the debugger, and prove the whole game is decided by one seed.
>
> **Files:** `target/src/rng.c`, `target/src/rng.h`

Most of the game looks random: enemies scatter their shots, pellets fan out, numbers
jump around. None of it is truly random. It all comes from one small generator with
one starting value. In this chapter you read that generator, work out its next value
with pencil and paper, and show that a single seed decides the entire game. You need
no debugger for any of it.

## The generator

Read `rng.c`. The whole engine of chance is three short functions:

```c
#define RNG_MUL 1664525u
#define RNG_INC 1013904223u

void rng_seed(rng_t *r, uint32_t seed) { r->state = seed; }

uint32_t rng_next(rng_t *r) {
  r->state = r->state * RNG_MUL + RNG_INC;
  return r->state;
}
```

This is a *linear congruential generator*, or LCG. "Linear" because it multiplies and
adds; "congruential" because it wraps around. The state is a `uint32_t` — a 32-bit
number — so every multiply and add is taken *modulo 2^32* (that is, only the low 32
bits are kept). `rng_seed` does one thing: it sets the state to the seed. From then
on, each call to `rng_next` makes the next value with the same formula:

```text
next = (state * 1664525 + 1013904223) mod 4294967296
```

`4294967296` is `2^32`. There is no clock, no hardware noise, nothing from outside.
Given the state, the next value is fixed.

## Predict the next value by hand

Pick a seed. Say the state starts at `6`. The next value is:

```text
6 * 1664525 + 1013904223
  = 9987150 + 1013904223
  = 1023891373
```

That is under `2^32`, so nothing wraps and the first value is `1023891373`. The
second value feeds that number back in:

```text
1023891373 * 1664525 + 1013904223  (keep the low 32 bits)
  = 3533853992
```

Doing more by hand gets tiring, so write the same formula in a few lines. This Python
needs no game and no debugger:

```py
state = 6
for i in range(5):
    state = (state * 1664525 + 1013904223) & 0xffffffff
    print(state)
```

`& 0xffffffff` keeps the low 32 bits — the same "modulo 2^32" the `uint32_t` does in
C. Run it:

```sh
python3 lcg.py
```

```text
1023891373
3533853992
3984799335
3822370970
1644435249
```

The first two lines match the hand calculation above, to the digit. The engine's
"randomness" is this list, and anyone who knows the seed can print it in advance.

## The same thing in C

If you would rather match the game's exact types, the C is almost the same. The
`uint32_t` does the wrapping for you:

```c
#include <stdint.h>
#include <stdio.h>

int main(void) {
  uint32_t state = 6;
  for (int i = 0; i < 5; ++i) {
    state = state * 1664525u + 1013904223u;
    printf("%u\n", state);
  }
}
```

```sh
clang -std=c11 -O2 lcg.c -o lcg && ./lcg
```

It prints the same five numbers. (The seed `6` here is only an example to follow; the
point is the method, not that one number.)

## One seed decides the whole game

Look back at `sim.h`. The simulation holds exactly one source of chance:

```c
rng_t rng;  // The only source of chance.
```

Every scatter, every random pick, every wandering enemy pulls from this one
generator. So once the seed is set, the entire run is settled before a single step is
played. Change nothing, and the game plays out the same way every time.

That is what the `--check` self-check proves. It seeds the generator, lets a bot play
the whole campaign, and counts the steps. Run it twice:

```sh
./kengine --check | tail -1
./kengine --check | tail -1
```

```text
check: ok
check: ok
```

And the campaign line is identical every run:

```text
campaign: 6 of 6 levels finished in 23826 steps
```

`23826` steps, every time. Not "about 23826" — the same number, because the seed is
the same and the generator has no other input. This determinism is the ground the
rest of the book stands on: you can measure a number, change one byte, and measure
again, and any difference is caused by your change and nothing else.

## Why a predictable generator is fine here

A game generator is built to be fast and repeatable, not secret. That is a feature:
it makes replays, self-tests and this course possible. The lesson to carry forward is
general — if a program's "random" values come from a seed you can see, they are not a
secret. Good places for real randomness (keys, tokens, nonces) use a generator the
operating system fills with true entropy, not a 32-bit LCG. Knowing the difference is
part of reading any program with clear eyes.

## Checkpoint

- You can state the LCG formula and explain what "modulo 2^32" means for a `uint32_t`.
- You can compute the next value from a seed by hand and reproduce the list in code.
- You can explain why one seed fixes the whole run, and why `--check` reports `23826`
  steps every time.

---

Back: [Chapter 14 - Watching Memory Change](chapter-14-watching-memory.md)  
Next: [Chapter 16 - Following a Shot](chapter-16-following-a-shot.md)
