/**
 * @file shot.c
 * @brief Shots, projectiles and explosions
 * @author Kevin Thomas
 * @date December 26, 2026
 *
 * MIT License
 *
 * Copyright (c) 2026 Kevin Thomas
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to
 * deal in the Software without restriction, including without limitation the
 * rights to use, copy, modify, merge, publish, distribute, sublicense, and/or
 * sell copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING
 * FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS
 * IN THE SOFTWARE.
 */

#include "shot.h"
#include "player.h"
#include "raymath.h"
#include <math.h>

// Longest reach of an instant shot.
#define SHOT_RANGE 40.0f
// Radius of a rocket explosion.
#define BLAST_RADIUS 2.5f
// Seconds of the pain flash.
#define HURT_TIME 0.15f
// Height of the muzzle below the eyes.
#define MUZZLE_DROP 0.2f
// Keeps a division safe when a ray points straight up.
#define TINY 0.000001f

/**
 * @brief Whether a thing is an enemy that still stands
 *
 * @param e thing
 * @return true for a living enemy
 */
static bool living(const ent_t *e) {
  return kind_is_enemy(e->kind) && !e->dead;
}

/**
 * @brief Distance along a ray to an enemy
 *
 * The enemy is an upright cylinder. The ray hits when it passes closer than
 * the radius on the map and between feet and head at that point.
 *
 * @param e enemy
 * @param o origin, y is height
 * @param d unit direction
 * @return distance, or -1 for a miss
 */
static float ray_ent(const ent_t *e, Vector3 o, Vector3 d) {
  Vector2 flat = {d.x, d.z}, to = {e->pos.x - o.x, e->pos.y - o.z};
  float t = Vector2DotProduct(to, flat) / fmaxf(Vector2LengthSqr(flat), TINY);
  float y = o.y + d.y * t - e->z;
  bool tall = y >= 0.0f && y <= KINDS[e->kind].height;
  float miss = Vector2Distance(to, Vector2Scale(flat, t));
  return tall && miss <= KINDS[e->kind].radius ? t : -1.0f;
}

/**
 * @brief Nearest living enemy on a ray
 *
 * @param s simulation
 * @param o origin
 * @param d unit direction
 * @param max longest distance
 * @return entity index, or -1
 */
static int ray_nearest(const sim_t *s, Vector3 o, Vector3 d, float max) {
  int best = -1;
  for (int i = 0; i < ENT_MAX; ++i)
    if (living(&s->ents[i]) && ray_ent(&s->ents[i], o, d) > 0.0f &&
        ray_ent(&s->ents[i], o, d) < max)
      best = i, max = ray_ent(&s->ents[i], o, d);
  return best;
}

/**
 * @brief Turn a direction sideways by a random angle
 *
 * @param s simulation
 * @param d direction
 * @param spread largest angle in radians
 * @return new direction
 */
static Vector3 scatter(sim_t *s, Vector3 d, float spread) {
  float a = (rng_float(&s->rng) * 2.0f - 1.0f) * spread;
  return Vector3RotateByAxisAngle(d, (Vector3){0, 1, 0}, a);
}

/**
 * @brief Lay an enemy down and count the kill
 *
 * @param s simulation
 * @param e enemy
 * @return none
 */
static void die(sim_t *s, ent_t *e) {
  e->dead = true, ++s->tally.kills, s->events |= EV_KILL;
  s->tally.score += KINDS[e->kind].amount;
}

void shot_hurt(sim_t *s, int i, float damage) {
  ent_t *e = &s->ents[i];
  if (e->dead)
    return;
  e->hp -= damage, e->awake = true, e->hurt = HURT_TIME, s->events |= EV_HIT;
  if (e->hp <= 0.0f)
    die(s, e);
}

/**
 * @brief Resolve one instant pellet
 *
 * @param s simulation
 * @param w weapon
 * @return none
 */
static void pellet(sim_t *s, const weapon_def_t *w) {
  Vector3 o = sim_eye(s), d = scatter(s, sim_look(s), w->spread);
  float wall = level_trace(&s->level, o, d, SHOT_RANGE);
  int i = ray_nearest(s, o, d, wall);
  if (i >= 0)
    shot_hurt(s, i, w->damage);
}

/**
 * @brief Launch one projectile of a weapon
 *
 * @param s simulation
 * @param w weapon
 * @return none
 */
static void launch(sim_t *s, const weapon_def_t *w) {
  Vector3 from = sim_eye(s);
  from.y -= MUZZLE_DROP;
  shot_launch(s, K_ROCKET, from, Vector3Scale(sim_look(s), w->speed),
              w->damage);
}

void shot_player(sim_t *s, const weapon_def_t *w) {
  for (int i = 0; i < w->pellets; ++i)
    (w->speed > 0.0f ? launch : pellet)(s, w);
}

/**
 * @brief Find a free entity slot
 *
 * @param s simulation
 * @return index, or -1 when all are used
 */
static int free_slot(const sim_t *s) {
  for (int i = 0; i < ENT_MAX; ++i)
    if (s->ents[i].kind == K_NONE)
      return i;
  return -1;
}

void shot_launch(sim_t *s, kind_t kind, Vector3 from, Vector3 vel,
                 float damage) {
  ent_t e = {.kind = kind, .z = from.y, .vel = vel, .damage = damage};
  int i = free_slot(s);
  e.pos = (Vector2){from.x, from.z};
  if (i >= 0)
    s->ents[i] = e;
}

/**
 * @brief Hurt every enemy near an explosion, less with distance
 *
 * @param s simulation
 * @param at center on the map
 * @param damage damage at the center
 * @return none
 */
static void blast(sim_t *s, Vector2 at, float damage) {
  for (int i = 0; i < ENT_MAX; ++i) {
    float d = Vector2Distance(at, s->ents[i].pos);
    if (kind_is_enemy(s->ents[i].kind) && d < BLAST_RADIUS)
      shot_hurt(s, i, damage * (1.0f - d / BLAST_RADIUS));
  }
  s->events |= EV_BOOM;
}

/**
 * @brief Whether a projectile touches an upright body
 *
 * @param e projectile
 * @param at body center
 * @param z body feet
 * @param r body radius
 * @param h body height
 * @return true on contact
 */
static bool touches(const ent_t *e, Vector2 at, float z, float r, float h) {
  return Vector2Distance(e->pos, at) < r + KINDS[e->kind].radius && e->z >= z &&
         e->z <= z + h;
}

/**
 * @brief Whether a rocket touches a living enemy
 *
 * @param s simulation
 * @param e rocket
 * @return true on contact
 */
static bool meets_enemy(const sim_t *s, const ent_t *e) {
  for (const ent_t *o = s->ents; o < s->ents + ENT_MAX; ++o)
    if (living(o) &&
        touches(e, o->pos, o->z, KINDS[o->kind].radius, KINDS[o->kind].height))
      return true;
  return false;
}

/**
 * @brief Move a rocket and explode it on contact
 *
 * @param s simulation
 * @param e rocket
 * @param wall true when it reached a wall
 * @return none
 */
static void tick_rocket(sim_t *s, ent_t *e, bool wall) {
  if (!wall && !meets_enemy(s, e))
    return;
  e->kind = K_NONE;
  blast(s, e->pos, e->damage);
}

/**
 * @brief Hurt the player when a fireball arrives
 *
 * @param s simulation
 * @param e fireball
 * @param wall true when it reached a wall
 * @return none
 */
static void tick_fireball(sim_t *s, ent_t *e, bool wall) {
  bool hit =
      touches(e, s->player.pos, s->player.z, PLAYER_RADIUS, PLAYER_HEIGHT);
  if (hit)
    player_hurt(s, e->damage);
  if (hit || wall)
    e->kind = K_NONE;
}

/**
 * @brief Move one projectile by one step
 *
 * @param s simulation
 * @param e projectile
 * @return none
 */
static void fly(sim_t *s, ent_t *e) {
  Vector3 from = {e->pos.x, e->z, e->pos.y};
  float step = Vector3Length(e->vel) * SIM_DT;
  Vector3 d = Vector3Normalize(e->vel);
  bool wall = level_trace(&s->level, from, d, step) < step;
  e->pos.x += d.x * step, e->z += d.y * step, e->pos.y += d.z * step;
  (e->kind == K_ROCKET ? tick_rocket : tick_fireball)(s, e, wall);
}

void shot_tick(sim_t *s) {
  for (int i = 0; i < ENT_MAX; ++i)
    if (s->ents[i].kind == K_FIREBALL || s->ents[i].kind == K_ROCKET)
      fly(s, &s->ents[i]);
}
