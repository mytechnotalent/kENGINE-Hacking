/**
 * @file level.c
 * @brief A loaded level with moving sectors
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

#include "level.h"
#include "raymath.h"
#include "textfile.h"
#include <math.h>
#include <string.h>

// Largest map file in bytes.
#define TEXT_MAX (512 * 1024)
// Distance between two samples of a ray.
#define TRACE_STEP 0.05f
// Longest view tested for the start direction.
#define VIEW_MAX 40.0f

// Corner signs of a square body.
static const float SIGNS[4][2] = {{-1, -1}, {1, -1}, {-1, 1}, {1, 1}};
// File text while loading.
static char text[TEXT_MAX];

/**
 * @brief Put every sector at its height from the file
 *
 * @param l level
 * @return none
 */
static void rest(level_t *l) {
  for (int i = 0; i < l->map.def_count; ++i)
    l->live[i] = (sector_t){l->map.defs[i].floor, l->map.defs[i].ceil};
}

bool level_load(level_t *l, const char *path) {
  memset(l, 0, sizeof(*l));
  l->map.error = TILED_JSON;
  if (file_read(path, text, sizeof(text)) < 0 || !tiled_load(&l->map, text))
    return false;
  return rest(l), true;
}

sectormap_t level_view(const level_t *l) {
  return (sectormap_t){l->map.width, l->map.height, l->map.cells, l->live,
                       l->map.def_count};
}

/**
 * @brief Sector id under one corner of a body
 *
 * @param l level
 * @param p center
 * @param r half width
 * @param i corner, 0 to 3
 * @return sector id, 0 when solid
 */
static int corner_id(const level_t *l, Vector2 p, float r, int i) {
  sectormap_t v = level_view(l);
  return sector_at(&v, (Vector2){p.x + SIGNS[i][0] * r, p.y + SIGNS[i][1] * r});
}

float level_floor(const level_t *l, Vector2 p, float r) {
  float best = -1000.0f;
  for (int i = 0; i < 4; ++i)
    if (corner_id(l, p, r, i) != 0)
      best = fmaxf(best, l->live[corner_id(l, p, r, i)].floor);
  return best;
}

void level_mark(const level_t *l, Vector2 p, float r, bool marks[DEF_MAX]) {
  for (int i = 0; i < 4; ++i)
    marks[corner_id(l, p, r, i)] = true;
}

/**
 * @brief Lowest ceiling above a square body
 *
 * @param l level
 * @param p center
 * @param r half width
 * @return ceiling height
 */
static float low_ceiling(const level_t *l, Vector2 p, float r) {
  float best = 1000.0f;
  for (int i = 0; i < 4; ++i)
    best = fminf(best, l->live[corner_id(l, p, r, i)].ceil);
  return best;
}

/**
 * @brief Whether a corner of a body is inside a wall
 *
 * @param l level
 * @param p center
 * @param r half width
 * @return true when any corner is solid
 */
static bool in_wall(const level_t *l, Vector2 p, float r) {
  for (int i = 0; i < 4; ++i)
    if (corner_id(l, p, r, i) == 0)
      return true;
  return false;
}

bool level_fits(const level_t *l, Vector2 p, float z, float r, float h) {
  if (in_wall(l, p, r))
    return false;
  float floor = level_floor(l, p, r);
  return floor - z <= STEP_UP && low_ceiling(l, p, r) - fmaxf(floor, z) >= h;
}

Vector2 level_slide(const level_t *l, Vector2 p, Vector2 move, float z, float r,
                    float h) {
  Vector2 x = {p.x + move.x, p.y};
  p = level_fits(l, x, z, r, h) ? x : p;
  Vector2 y = {p.x, p.y + move.y};
  return level_fits(l, y, z, r, h) ? y : p;
}

/**
 * @brief Whether a point is in open air
 *
 * @param l level
 * @param p point, y is height
 * @return false inside walls, floors and ceilings
 */
static bool open_at(const level_t *l, Vector3 p) {
  sectormap_t v = level_view(l);
  int id = sector_at(&v, (Vector2){p.x, p.z});
  return id != 0 && p.y >= l->live[id].floor && p.y <= l->live[id].ceil;
}

float level_trace(const level_t *l, Vector3 from, Vector3 dir, float max) {
  for (float t = 0.0f; t < max; t += TRACE_STEP)
    if (!open_at(l, Vector3Add(from, Vector3Scale(dir, t))))
      return t;
  return max;
}

bool level_sees(const level_t *l, Vector3 a, Vector3 b) {
  float d = Vector3Distance(a, b);
  Vector3 dir = Vector3Normalize(Vector3Subtract(b, a));
  return level_trace(l, a, dir, d) >= d;
}

int level_crossed(const level_t *l, Vector2 a, Vector2 b, int from) {
  for (int i = from; i < l->map.line_count; ++i)
    if (CheckCollisionLines(a, b, l->map.lines[i].a, l->map.lines[i].b, NULL))
      return i;
  return -1;
}

bool level_tag_center(const level_t *l, int tag, Vector2 *out) {
  int w = l->map.width;
  for (int i = 0; i < w * l->map.height; ++i)
    if (tag != 0 && l->map.defs[l->map.cells[i]].tag == tag)
      return *out = (Vector2){(float)(i % w) + 0.5f, (float)(i / w) + 0.5f},
             true;
  return false;
}

/**
 * @brief Free distance from the spawn in one quarter turn
 *
 * @param l level
 * @param quarter direction, 0 to 3
 * @return distance
 */
static float view_length(const level_t *l, int quarter) {
  float yaw = (float)quarter * PI / 2.0f;
  Vector2 s = {l->map.spawn.x + 0.5f, l->map.spawn.y + 0.5f};
  Vector3 from = {s.x, level_floor(l, s, 0.1f) + 1.0f, s.y};
  return level_trace(l, from, (Vector3){sinf(yaw), 0, -cosf(yaw)}, VIEW_MAX);
}

float level_start_yaw(const level_t *l) {
  int best = 0;
  for (int q = 1; q < 4; ++q)
    if (view_length(l, q) > view_length(l, best))
      best = q;
  return (float)best * PI / 2.0f;
}
