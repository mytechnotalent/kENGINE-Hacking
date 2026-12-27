/**
 * @file enemy.c
 * @brief Enemies that see, chase and attack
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

#include "enemy.h"
#include "player.h"
#include "raymath.h"
#include "shot.h"
#include <math.h>

// Steps between two updates of the walking field.
#define NAV_TICKS 15
// Longest side of a map.
#define SIDE_MAX 64
// Farthest an enemy can see.
#define SIGHT 18.0f
// Warning time before an attack lands.
#define WIND_TIME 0.35f
// Walking steps a shot can be heard.
#define NOISE_STEPS 14
// Distance at which an instant attack always misses.
#define MISS_RANGE 18.0f
// Angle between the three fireballs of an angry boss.
#define FAN_ANGLE 0.25f
// Closer than this an enemy stops walking.
#define NEAR 0.9f
// Half width used for walking, the same for every enemy.
#define BODY 0.3f

// Cooldown factor for easy, normal and hard.
static const float SKILL_WAIT[3] = {1.4f, 1.0f, 0.75f};
// Neighbor steps.
static const Vector2 DIRS[4] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
// Letters of the walking grid and a pointer to each row.
static char text[SIDE_MAX][SIDE_MAX + 1];
static const char *rows[SIDE_MAX];

/**
 * @brief Letter for a cell on the walking grid
 *
 * @param s simulation
 * @param i cell index
 * @return '#' when an enemy cannot stand there, '.' otherwise
 */
static char nav_cell(const sim_t *s, int i) {
  sector_t c = s->level.live[s->level.map.cells[i]];
  bool open = s->level.map.cells[i] != 0 && c.ceil - c.floor >= 1.0f;
  return open ? '.' : '#';
}

/**
 * @brief Build the walking grid from the current heights
 *
 * A map with a side above SIDE_MAX gives an empty grid.
 *
 * @param s simulation
 * @return grid, valid until the next call
 */
static grid_t nav_grid(const sim_t *s) {
  int w = s->level.map.width, h = s->level.map.height;
  if (w > SIDE_MAX || h > SIDE_MAX)
    return (grid_t){0, 0, rows};
  for (int i = 0; i < w * h; ++i)
    text[i / w][i % w] = nav_cell(s, i), rows[i / w] = text[i / w];
  return (grid_t){w, h, rows};
}

void enemy_navigate(sim_t *s) {
  grid_t g = nav_grid(s);
  cell_t at = {(int)s->player.pos.x, (int)s->player.pos.y};
  path_field(&s->nav, &g, at);
}

int enemy_steps(const sim_t *s, Vector2 p) {
  int x = (int)p.x, y = (int)p.y;
  if (x < 0 || y < 0 || x >= s->nav.width || y >= s->nav.height)
    return -1;
  return s->nav.dist[y * s->nav.width + x];
}

/**
 * @brief Point an enemy aims at and is seen from
 *
 * @param e enemy
 * @return point at three quarters of its height
 */
static Vector3 head(const ent_t *e) {
  return (Vector3){e->pos.x, e->z + KINDS[e->kind].height * 0.75f, e->pos.y};
}

/**
 * @brief Whether an enemy has a free view of the player
 *
 * @param s simulation
 * @param e enemy
 * @return true when nothing is in between
 */
static bool sees(const sim_t *s, const ent_t *e) {
  if (Vector2Distance(e->pos, s->player.pos) > SIGHT)
    return false;
  return level_sees(&s->level, head(e), sim_eye(s));
}

/**
 * @brief Whether one point has fewer steps to the player than another
 *
 * @param s simulation
 * @param a first point
 * @param b second point
 * @return true when a leads to the player and b is farther or cut off
 */
static bool nearer(const sim_t *s, Vector2 a, Vector2 b) {
  int m = enemy_steps(s, a), n = enemy_steps(s, b);
  return m >= 0 && (n < 0 || m < n);
}

/**
 * @brief Center of the neighbor cell that is closest to the player
 *
 * @param s simulation
 * @param p enemy position
 * @return point to walk to, the enemy's own cell when there is none
 */
static Vector2 next_cell(const sim_t *s, Vector2 p) {
  Vector2 c = {floorf(p.x) + 0.5f, floorf(p.y) + 0.5f}, best = c;
  for (int d = 0; d < 4; ++d)
    if (nearer(s, Vector2Add(c, DIRS[d]), best))
      best = Vector2Add(c, DIRS[d]);
  return best;
}

/**
 * @brief Whether a step brings an enemy too close to one other
 *
 * Moving apart is always allowed, so two enemies never lock each other.
 *
 * @param e enemy
 * @param o other thing
 * @param to new position of e
 * @return true when o is a living enemy and the step ends in it
 */
static bool bumps(const ent_t *e, const ent_t *o, Vector2 to) {
  float d = Vector2Distance(to, o->pos);
  return kind_is_enemy(o->kind) && !o->dead &&
         d < KINDS[e->kind].radius + KINDS[o->kind].radius &&
         d < Vector2Distance(e->pos, o->pos);
}

/**
 * @brief Whether a step would push an enemy into another one
 *
 * @param s simulation
 * @param e enemy
 * @param to new position
 * @return true when another living enemy is in the way
 */
static bool crowded(const sim_t *s, const ent_t *e, Vector2 to) {
  for (int i = 0; i < ENT_MAX; ++i)
    if (&s->ents[i] != e && bumps(e, &s->ents[i], to))
      return true;
  return false;
}

/**
 * @brief Walk toward the player
 *
 * @param s simulation
 * @param e enemy
 * @param seen true walks straight, false follows the walking field
 * @return none
 */
static void chase(sim_t *s, ent_t *e, bool seen) {
  float step = KINDS[e->kind].speed * SIM_DT;
  Vector2 goal = seen ? s->player.pos : next_cell(s, e->pos);
  Vector2 to = Vector2MoveTowards(e->pos, goal, step);
  to = crowded(s, e, to) ? e->pos : to, to = Vector2Subtract(to, e->pos);
  e->pos = level_slide(&s->level, e->pos, to, e->z, BODY, 1.0f);
  e->z = level_floor(&s->level, e->pos, BODY);
}

/**
 * @brief Throw one fireball toward the player
 *
 * @param s simulation
 * @param e enemy
 * @param angle sideways angle in radians
 * @return none
 */
static void throw_one(sim_t *s, const ent_t *e, float angle) {
  Vector3 from = head(e), to = sim_eye(s);
  to.y -= 0.4f;
  Vector3 d = Vector3Normalize(Vector3Subtract(to, from));
  d = Vector3RotateByAxisAngle(d, (Vector3){0, 1, 0}, angle);
  shot_launch(s, K_FIREBALL, from, Vector3Scale(d, KINDS[e->kind].shot),
              KINDS[e->kind].damage);
}

/**
 * @brief Throw one fireball, or three when a boss is badly hurt
 *
 * @param s simulation
 * @param e enemy
 * @return none
 */
static void throw_shots(sim_t *s, const ent_t *e) {
  throw_one(s, e, 0.0f);
  if (e->kind != K_BOSS || e->hp > KINDS[K_BOSS].hp / 2.0f)
    return;
  throw_one(s, e, FAN_ANGLE), throw_one(s, e, -FAN_ANGLE);
}

/**
 * @brief Whether an instant attack hits, less likely from far away
 *
 * @param s simulation
 * @param e enemy
 * @return true on a hit
 */
static bool reaches(sim_t *s, const ent_t *e) {
  float d = Vector2Distance(e->pos, s->player.pos);
  return d <= KINDS[e->kind].range + 0.4f && sees(s, e) &&
         rng_float(&s->rng) > d / MISS_RANGE;
}

/**
 * @brief Let a prepared attack land
 *
 * @param s simulation
 * @param e enemy
 * @return none
 */
static void strike(sim_t *s, ent_t *e) {
  if (KINDS[e->kind].shot > 0.0f)
    throw_shots(s, e);
  else if (reaches(s, e))
    player_hurt(s, KINDS[e->kind].damage);
}

/**
 * @brief Start the warning before an attack
 *
 * @param s simulation
 * @param e enemy
 * @return none
 */
static void prepare(const sim_t *s, ent_t *e) {
  e->wind = WIND_TIME;
  e->timer = KINDS[e->kind].cooldown * SKILL_WAIT[s->skill];
}

/**
 * @brief Prepare an attack, or walk when it is not possible
 *
 * @param s simulation
 * @param e enemy
 * @return none
 */
static void decide(sim_t *s, ent_t *e) {
  bool seen = sees(s, e);
  float d = Vector2Distance(e->pos, s->player.pos);
  if (seen && d <= KINDS[e->kind].range && e->timer <= 0.0f)
    prepare(s, e);
  else if (d > NEAR)
    chase(s, e, seen);
}

/**
 * @brief One step of an enemy that has noticed the player
 *
 * @param s simulation
 * @param e enemy
 * @return none
 */
static void hunt(sim_t *s, ent_t *e) {
  bool ready = e->wind <= 0.0f;
  e->timer = fmaxf(0.0f, e->timer - SIM_DT), e->wind -= SIM_DT;
  if (ready)
    decide(s, e);
  else if (e->wind <= 0.0f)
    strike(s, e);
}

/**
 * @brief One step of one enemy
 *
 * @param s simulation
 * @param e enemy
 * @return none
 */
static void think(sim_t *s, ent_t *e) {
  e->hurt = fmaxf(0.0f, e->hurt - SIM_DT);
  if (!e->awake)
    e->awake = sees(s, e);
  else
    hunt(s, e);
}

/**
 * @brief Wake the enemies who hear a shot
 *
 * Noise walks through open doors and around corners, like a person would.
 *
 * @param s simulation
 * @return none
 */
static void hear(sim_t *s) {
  for (int i = 0; i < ENT_MAX; ++i) {
    int steps = enemy_steps(s, s->ents[i].pos);
    if (kind_is_enemy(s->ents[i].kind) && steps >= 0 && steps <= NOISE_STEPS)
      s->ents[i].awake = true;
  }
}

void enemy_tick(sim_t *s) {
  s->events &EV_SHOT ? hear(s) : (void)0;
  s->tick % NAV_TICKS == 0 ? enemy_navigate(s) : (void)0;
  for (int i = 0; i < ENT_MAX; ++i)
    if (kind_is_enemy(s->ents[i].kind) && !s->ents[i].dead)
      think(s, &s->ents[i]);
}
