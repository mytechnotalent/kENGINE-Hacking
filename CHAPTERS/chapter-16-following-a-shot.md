# Chapter 16 - Following a Shot

> **Before you start:** [Chapter 15 - The Random Number Generator](chapter-15-the-rng.md)
>
> **Goal:** Break on the hitscan path and read the box a bullet hit.
>
> **Files:** `target/src/shot.c`, `target/src/sim.h`

When the player fires a pistol or shotgun, the game does not create a flying bullet.
It draws an invisible line straight out of the player's eyes and asks "what is the
first enemy on this line?" That is a *hitscan*: the hit is decided in the same step
the trigger is pulled. This chapter follows that line from the trigger to the enemy
it strikes, in the real `shot.c`.

## The path of a shot

Read `shot.c` top to bottom and the path is short. `shot_player` fires a weapon's
pellets. For an instant weapon each pellet goes through `pellet`:

```c
static void pellet(sim_t *s, const weapon_def_t *w) {
  Vector3 o = sim_eye(s), d = scatter(s, sim_look(s), w->spread);
  float wall = level_trace(&s->level, o, d, SHOT_RANGE);
  int i = ray_nearest(s, o, d, wall);
  if (i >= 0)
    shot_hurt(s, i, w->damage);
}
```

Read it as four steps:

1. `o` is the origin — the player's eyes. `d` is the direction, turned sideways a
   little by `scatter`, which is where the weapon's `spread` and the random generator
   from Chapter 15 come in.
2. `level_trace` walks the line until it meets a wall and returns that distance. A
   shot cannot pass through a wall, so the wall is the longest the shot can reach.
3. `ray_nearest` finds the closest living enemy on the line, no farther than the
   wall.
4. If there is one (`i >= 0`), `shot_hurt` takes `w->damage` off that enemy.

## The box a bullet hits

An enemy is not a point. The game treats it as an upright cylinder — a round post
with a radius and a height. `ray_ent` is where the line meets that post:

```c
static float ray_ent(const ent_t *e, Vector3 o, Vector3 d) {
  Vector2 flat = {d.x, d.z}, to = {e->pos.x - o.x, e->pos.y - o.z};
  float t = Vector2DotProduct(to, flat) / fmaxf(Vector2LengthSqr(flat), TINY);
  float y = o.y + d.y * t - e->z;
  bool tall = y >= 0.0f && y <= KINDS[e->kind].height;
  float miss = Vector2Distance(to, Vector2Scale(flat, t));
  return tall && miss <= KINDS[e->kind].radius ? t : -1.0f;
}
```

It finds `t`, the point on the line closest to the enemy's center on the map, then
checks two things:

- **Height:** is the line, at that point, between the enemy's feet (`e->z`) and its
  head (`e->z + KINDS[e->kind].height`)? That is the `tall` test.
- **Width:** does the line pass closer than the enemy's `radius`? That is the `miss`
  test.

Both the radius and the height come from the `KINDS` table in `defs.h`, one row per
kind of thing. If the line clears both tests, `ray_ent` returns the distance `t`;
otherwise it returns `-1` for a miss. `ray_nearest` calls this for every enemy and
keeps the nearest hit.

## Break where the hit lands

The function that actually lowers an enemy's health is `shot_hurt`:

```c
void shot_hurt(sim_t *s, int i, float damage) {
  ent_t *e = &s->ents[i];
  if (e->dead)
    return;
  e->hp -= damage, e->awake = true, e->hurt = HURT_TIME, s->events |= EV_HIT;
  if (e->hp <= 0.0f)
    die(s, e);
}
```

Like the other engine functions, `shot_hurt` resolves by name in lldb, so you need no
address. On the signed `study` copy from Chapter 13:

```sh
lldb ./study
(lldb) breakpoint set --name shot_hurt
(lldb) run --check
```

When it stops, the three arguments are in registers, following the rule you used in
Chapter 13: the first integer argument in `x0`, the next in `w1`, the `float` in
`s0`.

```sh
(lldb) register read x0 w1 s0
```

- `x0` is `sim_t *s`, the whole game state.
- `w1` is `i`, the entity index — *which* enemy was hit.
- `s0` is `damage`, how much it takes.

The index `i` is the key. It says which slot of the enemy array was struck, and in
Chapter 17 you will read that slot to see the enemy itself. To read the enemy's
health right here, follow `&s->ents[i]` to its `hp` field with `memory read`, the
same way you read the player's health in Chapter 14. The exact numbers depend on the
run, so read them off *your* build rather than trusting a printed value.

## See which weapon it was

`shot_hurt` is called from `pellet` (an instant weapon) and also from `blast` (a
rocket explosion). A backtrace tells the two apart:

```sh
(lldb) bt 4
```

If `pellet` is in the chain, it was a hitscan shot like the pistol. If `blast` is in
the chain, it was splash damage from a rocket. Reading the backtrace is how you learn
*why* a function ran, not only *that* it ran.

## Why follow a shot at all

Tracing one shot from trigger to target shows you how the game turns a key press into
a change in an enemy's health, with every step visible and nothing hidden. You are
reading your own build to understand it. You change nothing: a breakpoint and
`register read` only look. That understanding is what lets you reason about whether
the game's checks are strong, which is the real work of the later chapters.

## Checkpoint

- You can name the four steps a hitscan shot takes, from `sim_eye` to `shot_hurt`.
- You can explain the cylinder test in `ray_ent`: the height check and the radius
  check, both from the `KINDS` table.
- You can break on `shot_hurt`, read `x0`, `w1` and `s0`, and say what each holds.

---

Back: [Chapter 15 - The Random Number Generator](chapter-15-the-rng.md)  
Next: [Chapter 17 - Mapping the Enemies](chapter-17-mapping-the-enemies.md)
