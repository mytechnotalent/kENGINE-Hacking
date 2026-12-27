/**
 * @file polish.c
 * @brief Effects that only listen to the game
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

#include "polish.h"
#include "raymath.h"
#include <math.h>
#include <string.h>

// How much of each effect is lost per second.
#define SHAKE_FADE 2.5f
#define RED_FADE 1.6f
#define WHITE_FADE 1.8f
// Damage that gives the full effect.
#define FULL_DAMAGE 30.0f
// Strength of the flash for an item.
#define PICKUP_FLASH 0.35f
// Distance at which an explosion no longer shakes the screen.
#define BOOM_RANGE 14.0f
// Longest shot, the same as in shot.c.
#define SHOT_RANGE 40.0f
// Sparks for one pellet and for one explosion.
#define PELLET_SPARKS 3
#define BOOM_SPARKS 24
// Speed of sparks, and how fast they fall.
#define SPARK_SPEED 2.5f
#define SPARK_GRAVITY 9.0f
// Largest shift of the camera in units.
#define SHAKE_SIZE 0.08f
// Seed of the effects.
#define POLISH_SEED 64738u

/**
 * @brief Remember what the next step is compared with
 *
 * @param p effects
 * @param s simulation
 * @return none
 */
static void remember(polish_t *p, const sim_t *s) {
  p->last = s->player.pos;
  p->body = s->player.health.hp + s->player.health.armor;
  for (int i = 0; i < ENT_MAX; ++i)
    p->rocket[i] = s->ents[i].kind == K_ROCKET;
}

void polish_reset(polish_t *p, const sim_t *s) {
  memset(p, 0, sizeof(*p));
  rng_seed(&p->rng, POLISH_SEED);
  remember(p, s);
}

/**
 * @brief Lower a strength for one step
 *
 * @param v strength
 * @param speed loss per second
 * @return new strength, never below 0
 */
static float fade(float v, float speed) {
  return fmaxf(0.0f, v - speed * SIM_DT);
}

/**
 * @brief Random number between -1 and 1 from the generator of the effects
 *
 * @param p effects
 * @return number
 */
static float wobble(polish_t *p) { return rng_float(&p->rng) * 2.0f - 1.0f; }

/**
 * @brief Throw some sparks into the air
 *
 * @param p effects
 * @param at place
 * @param count number of sparks
 * @return none
 */
static void burst(polish_t *p, Vector3 at, int count) {
  for (int i = 0; i < count; ++i) {
    Vector3 v = {wobble(p), wobble(p), wobble(p)};
    v = Vector3Scale(v, SPARK_SPEED);
    p->sparks[p->next] = (spark_t){at, v, SPARK_TIME};
    p->next = (p->next + 1) % SPARK_MAX;
  }
}

/**
 * @brief Move every spark and let it fall
 *
 * @param p effects
 * @return none
 */
static void fly(polish_t *p) {
  for (spark_t *k = p->sparks; k < p->sparks + SPARK_MAX; ++k) {
    k->pos = Vector3Add(k->pos, Vector3Scale(k->vel, SIM_DT));
    k->vel.y -= SPARK_GRAVITY * SIM_DT;
    k->life = fmaxf(0.0f, k->life - SIM_DT);
  }
}

/**
 * @brief Whether a shot meets one enemy, as shot.c decides it
 *
 * @param e thing
 * @param o origin of the shot
 * @param d unit direction
 * @param t distance at which the shot passes the thing
 * @return true for a hit on a living enemy
 */
static bool meets(const ent_t *e, Vector3 o, Vector3 d, float t) {
  Vector3 at = Vector3Add(o, Vector3Scale(d, t));
  float miss = Vector2Distance(e->pos, (Vector2){at.x, at.z});
  return kind_is_enemy(e->kind) && !e->dead && t > 0.0f && at.y >= e->z &&
         at.y <= e->z + KINDS[e->kind].height && miss <= KINDS[e->kind].radius;
}

/**
 * @brief Distance along a shot to one enemy
 *
 * @param e thing
 * @param o origin of the shot
 * @param d unit direction
 * @return distance, SHOT_RANGE for a miss
 */
static float body_at(const ent_t *e, Vector3 o, Vector3 d) {
  Vector2 flat = {d.x, d.z}, to = {e->pos.x - o.x, e->pos.y - o.z};
  float t = Vector2DotProduct(to, flat) / fmaxf(Vector2LengthSqr(flat), 1e-6f);
  return meets(e, o, d, t) ? t : SHOT_RANGE;
}

/**
 * @brief Distance until a pellet meets a wall or an enemy
 *
 * @param s simulation
 * @param o origin
 * @param d unit direction
 * @return distance
 */
static float landing(const sim_t *s, Vector3 o, Vector3 d) {
  float t = level_trace(&s->level, o, d, SHOT_RANGE);
  for (const ent_t *e = s->ents; e < s->ents + ENT_MAX; ++e)
    t = fminf(t, body_at(e, o, d));
  return t;
}

/**
 * @brief Direction of the next pellet, turned like in the simulation
 *
 * The same random numbers give the same angles.
 *
 * @param s simulation
 * @param chance random numbers, one is used
 * @param spread largest angle in radians
 * @return unit direction
 */
static Vector3 pellet(const sim_t *s, rng_t *chance, float spread) {
  float a = (rng_float(chance) * 2.0f - 1.0f) * spread;
  return Vector3RotateByAxisAngle(sim_look(s), (Vector3){0, 1, 0}, a);
}

/**
 * @brief Find every pellet of a shot again and throw sparks where it landed
 *
 * @param p effects
 * @param s simulation
 * @param chance random numbers from before the step
 * @return none
 */
static void land_pellets(polish_t *p, const sim_t *s, rng_t chance) {
  const weapon_def_t *w = &WEAPONS[s->player.weapon];
  Vector3 o = sim_eye(s);
  for (int i = 0; w->speed <= 0.0f && i < w->pellets; ++i) {
    Vector3 d = pellet(s, &chance, w->spread);
    burst(p, Vector3Add(o, Vector3Scale(d, landing(s, o, d))), PELLET_SPARKS);
  }
}

/**
 * @brief Shake and throw sparks for one explosion
 *
 * @param p effects
 * @param s simulation
 * @param e slot of the rocket that exploded
 * @return none
 */
static void boom(polish_t *p, const sim_t *s, const ent_t *e) {
  float d = Vector2Distance(e->pos, s->player.pos);
  p->shake = fmaxf(p->shake, 1.0f - d / BOOM_RANGE);
  burst(p, (Vector3){e->pos.x, e->z, e->pos.y}, BOOM_SPARKS);
}

/**
 * @brief Find the rockets that are gone since the last step
 *
 * @param p effects
 * @param s simulation
 * @return none
 */
static void find_booms(polish_t *p, const sim_t *s) {
  for (int i = 0; i < ENT_MAX; ++i)
    if (p->rocket[i] && s->ents[i].kind == K_NONE)
      boom(p, s, &s->ents[i]);
}

/**
 * @brief Flash and shake for damage, flash for an item
 *
 * @param p effects
 * @param s simulation
 * @return none
 */
static void feel(polish_t *p, const sim_t *s) {
  float body = s->player.health.hp + s->player.health.armor;
  float part = Clamp((p->body - body) / FULL_DAMAGE, 0.1f, 1.0f);
  if (s->events & EV_HURT)
    p->red = fmaxf(p->red, part), p->shake = fmaxf(p->shake, part);
  if (s->events & EV_PICKUP)
    p->white = PICKUP_FLASH;
}

/**
 * @brief Count the way and put a foot down after every stride
 *
 * A jump through a teleporter and a fall are no walking.
 *
 * @param p effects
 * @param s simulation
 * @return none
 */
static void walk(polish_t *p, const sim_t *s) {
  bool feet = s->player.vz == 0.0f && !(s->events & EV_TELEPORT);
  p->walked += feet ? Vector2Distance(p->last, s->player.pos) : 0.0f;
  p->footstep = p->walked >= STRIDE;
  p->walked -= p->footstep ? STRIDE : 0.0f;
}

void polish_step(polish_t *p, const sim_t *s, rng_t chance) {
  p->shake = fade(p->shake, SHAKE_FADE), p->red = fade(p->red, RED_FADE);
  p->white = fade(p->white, WHITE_FADE), ++p->clock;
  fly(p), feel(p, s), walk(p, s), find_booms(p, s);
  if (s->events & EV_SHOT)
    land_pellets(p, s, chance);
  remember(p, s);
}

Camera3D polish_camera(const polish_t *p, Camera3D c) {
  float size = p->shake * p->shake * SHAKE_SIZE, t = (float)p->clock;
  Vector3 shift = {sinf(t * 1.9f) * size, sinf(t * 2.7f) * size,
                   cosf(t * 2.3f) * size};
  c.position = Vector3Add(c.position, shift);
  c.target = Vector3Add(c.target, Vector3Scale(shift, 0.5f));
  return c;
}
