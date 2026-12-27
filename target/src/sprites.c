/**
 * @file sprites.c
 * @brief Drawing enemies and items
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

#include "sprites.h"
#include "mods.h"
#include "raymath.h"
#include "rlgl.h"
#include "world.h"
#include <math.h>
#include <stdlib.h>

// Enemy pictures, one per kind from K_GRUNT to K_BOSS.
#define ENEMIES (K_BOSS - K_GRUNT + 1)
// Item pictures in one row.
#define ITEMS (K_ROCKET - K_MEDKIT + 1)
// Steps per walking picture.
#define WALK_TICKS 9
// How long the attack picture stays, in seconds.
#define FLASH_TIME 0.55f
// Part of an enemy picture that the body fills, and the space below it.
#define BODY_PART 0.8f
#define FOOT_PART 0.0625f

/**
 * @brief One thing to draw and how far away it is
 */
typedef struct {
  const ent_t *e; // Thing.
  float d;        // Distance.
} entry_t;

// Enemy files in the order of kind_t, then the items.
static const char *const FILES[ENEMIES + 1] = {
    "assets/grunt.png",  "assets/hound.png", "assets/imp.png",
    "assets/gunner.png", "assets/brute.png", "assets/warlock.png",
    "assets/boss.png",   "assets/items.png"};
// Corners of a picture: left or right, top or bottom.
static const float AT[4][2] = {{0, 1}, {1, 1}, {1, 0}, {0, 0}};
// Enemy sheets, then the item sheet.
static Texture2D sheets[ENEMIES + 1];
// Things of the current frame, sorted from far to near.
static entry_t order[ENT_MAX];

bool sprites_load(void) {
  bool ok = true;
  for (int i = 0; i <= ENEMIES; ++i)
    sheets[i] = LoadTexture(mods_file(FILES[i])), ok = ok && sheets[i].id != 0;
  return ok;
}

void sprites_unload(void) {
  for (int i = 0; i <= ENEMIES; ++i)
    UnloadTexture(sheets[i]);
}

int sprites_frame(const ent_t *e, int tick) {
  float since = KINDS[e->kind].cooldown - e->timer;
  if (e->dead || e->hurt > 0.0f)
    return e->dead ? 7 : 6;
  if (e->timer > 0.0f && since < FLASH_TIME)
    return e->wind > 0.0f ? 4 : 5;
  return e->awake ? tick / WALK_TICKS % 4 : 0;
}

/**
 * @brief Direction to the right of the line from the viewer to a thing
 *
 * @param base thing
 * @param eye viewer
 * @return unit direction, flat on the map
 */
static Vector3 right_of(Vector3 base, Vector3 eye) {
  Vector2 to = Vector2Normalize((Vector2){base.x - eye.x, base.z - eye.z});
  return (Vector3){-to.y, 0.0f, to.x};
}

/**
 * @brief Send one corner of an upright picture to the graphics card
 *
 * @param uv part of the sheet
 * @param base middle of the lower edge
 * @param right unit direction to the right
 * @param size width and height
 * @param at corner in the picture: 0 left or 1 right, 0 top or 1 bottom
 * @return none
 */
static void corner(Rectangle uv, Vector3 base, Vector3 right, float size,
                   const float at[2]) {
  Vector3 p = Vector3Add(base, Vector3Scale(right, (at[0] - 0.5f) * size));
  rlTexCoord2f(uv.x + at[0] * uv.width, uv.y + at[1] * uv.height);
  rlVertex3f(p.x, p.y + (1.0f - at[1]) * size, p.z);
}

/**
 * @brief Draw an upright picture that always faces the viewer
 *
 * @param t sheet
 * @param uv part of the sheet, 0 to 1
 * @param base middle of the lower edge
 * @param size width and height in units
 * @param eye viewer
 * @return none
 */
static void billboard(Texture2D t, Rectangle uv, Vector3 base, float size,
                      Vector3 eye) {
  float c = world_light(Vector3Distance(base, eye));
  rlSetTexture(t.id), rlBegin(RL_QUADS), rlColor4f(c, c, c, 1.0f);
  for (int i = 0; i < 4; ++i)
    corner(uv, base, right_of(base, eye), size, AT[i]);
  rlEnd(), rlSetTexture(0);
}

/**
 * @brief Draw one enemy
 *
 * @param s simulation
 * @param e enemy
 * @param eye viewer
 * @return none
 */
static void draw_enemy(const sim_t *s, const ent_t *e, Vector3 eye) {
  int f = sprites_frame(e, s->tick);
  float size = KINDS[e->kind].height / BODY_PART;
  Rectangle uv = {(float)(f % 4) / 4.0f, (float)(f / 4) / 2.0f, 0.25f, 0.5f};
  Vector3 base = {e->pos.x, e->z - size * FOOT_PART, e->pos.y};
  billboard(sheets[e->kind - K_GRUNT], uv, base, size, eye);
}

/**
 * @brief Draw one item or projectile
 *
 * @param e thing
 * @param eye viewer
 * @return none
 */
static void draw_item(const ent_t *e, Vector3 eye) {
  bool flies = e->kind >= K_FIREBALL;
  float size = flies ? 0.5f : 0.7f;
  Rectangle uv = {(float)(e->kind - K_MEDKIT) / ITEMS, 0, 1.0f / ITEMS, 1};
  Vector3 base = {e->pos.x, flies ? e->z - size / 2.0f : e->z, e->pos.y};
  billboard(sheets[ENEMIES], uv, base, size, eye);
}

/**
 * @brief Order for qsort: far things first
 *
 * @param a first entry
 * @param b second entry
 * @return negative when a is farther
 */
static int farther(const void *a, const void *b) {
  float x = ((const entry_t *)a)->d, y = ((const entry_t *)b)->d;
  return (x < y) - (x > y);
}

/**
 * @brief Collect everything to draw
 *
 * @param s simulation
 * @param eye viewer
 * @return number of entries
 */
static int collect(const sim_t *s, Vector3 eye) {
  int n = 0;
  for (const ent_t *e = s->ents; e < s->ents + ENT_MAX; ++e)
    if (e->kind != K_NONE)
      order[n++] = (entry_t){e, hypotf(e->pos.x - eye.x, e->pos.y - eye.z)};
  return n;
}

void sprites_draw(const sim_t *s, Vector3 eye) {
  int n = collect(s, eye);
  qsort(order, (size_t)n, sizeof(order[0]), farther);
  for (int i = 0; i < n; ++i)
    kind_is_enemy(order[i].e->kind) ? draw_enemy(s, order[i].e, eye)
                                    : draw_item(order[i].e, eye);
}
