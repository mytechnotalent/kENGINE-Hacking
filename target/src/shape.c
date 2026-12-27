/**
 * @file shape.c
 * @brief The floors, ceilings and walls of a level as triangles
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

#include "shape.h"
#include "raymath.h"
#include "world.h"
#include <math.h>
#include <stdlib.h>

// Tiles per row and column of the picture.
#define TILES 4
// Half a texel of the 512 pixel picture, keeps neighbors from bleeding in.
#define INSET (0.5f / 512.0f)

/**
 * @brief One corner of a piece
 */
typedef struct {
  Vector3 pos; // Place, y is height.
  Vector2 uv;  // Place in the tile picture.
  float light; // Brightness before distance.
} corner_t;

// Neighbor steps, and the two corners of the cell side they cross.
static const int DIRS[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
static const int SIDES[4][4] = {
    {1, 0, 1, 1}, {0, 1, 0, 0}, {1, 1, 0, 1}, {0, 0, 1, 0}};
// Brightness of the four wall directions, so that corners stand out.
static const float FACING[4] = {0.8f, 0.8f, 1.0f, 1.0f};
// Corners of a wall piece: left or right end, bottom or top.
static const int AT[4][2] = {{0, 0}, {1, 0}, {1, 1}, {0, 1}};
// Corners of a piece in the order of its two triangles.
static const int SPLIT[6] = {0, 1, 2, 0, 2, 3};
// The piece that is being collected.
static corner_t quad[4];
// The shape that is being built.
static shape_t *out;

/**
 * @brief Store one corner of a triangle, or only count it when it does not fit
 *
 * @param c corner
 * @return none
 */
static void store(const corner_t *c) {
  if (out->count < out->capacity) {
    out->pos[out->count] = c->pos, out->uv[out->count] = c->uv;
    out->light[out->count] = c->light;
  }
  ++out->count;
}

/**
 * @brief Collect one corner of a piece, the last one stores both triangles
 *
 * @param i corner of the piece, 0 to 3
 * @param p position
 * @param tile tile number from 1
 * @param at place inside the tile, 0 to 1
 * @param light brightness before distance
 * @return none
 */
static void corner(int i, Vector3 p, int tile, Vector2 at, float light) {
  float size = 1.0f / TILES - 2.0f * INSET;
  float u = (float)((tile - 1) % TILES) / TILES + INSET + at.x * size;
  float v = (float)((tile - 1) / TILES) / TILES + INSET + at.y * size;
  quad[i] = (corner_t){p, {u, v}, light};
  for (int k = 0; k < 6 && i == 3; ++k)
    store(&quad[SPLIT[k]]);
}

/**
 * @brief Collect the floor or ceiling of one cell
 *
 * @param x column
 * @param y row
 * @param h height
 * @param tile tile number
 * @param up true for floors, false for ceilings
 * @return none
 */
static void flat(int x, int y, float h, int tile, bool up) {
  static const int ORDER[2][4] = {{0, 1, 2, 3}, {0, 3, 2, 1}};
  for (int i = 0; i < 4; ++i) {
    const int *at = AT[ORDER[up][i]];
    Vector2 a = {(float)at[0], (float)at[1]};
    corner(i, (Vector3){(float)x + a.x, h, (float)y + a.y}, tile, a, 0.9f);
  }
}

/**
 * @brief Collect one wall piece, at most one unit tall
 *
 * @param x column
 * @param y row
 * @param d direction the piece blocks
 * @param span bottom and top
 * @param tile tile number
 * @return none
 */
static void piece(int x, int y, int d, Vector2 span, int tile) {
  for (int i = 0; i < 4; ++i) {
    const int *side = &SIDES[d][AT[i][0] * 2];
    float h = AT[i][1] ? span.y : span.x;
    Vector2 at = {(float)AT[i][0], 1.0f - h + span.x};
    corner(i, (Vector3){x + side[0], h, y + side[1]}, tile, at, FACING[d]);
  }
}

/**
 * @brief Collect a wall span as a stack of pieces
 *
 * @param x column
 * @param y row
 * @param d direction
 * @param s bottom and top, nothing is stored when they are the wrong way round
 * @param tile tile number
 * @return none
 */
static void stack(int x, int y, int d, Vector2 s, int tile) {
  for (float h = s.x; h < s.y; h += 1.0f)
    piece(x, y, d, (Vector2){h, fminf(h + 1.0f, s.y)}, tile);
}

/**
 * @brief Wall tile of a cell, from the walls layer
 *
 * @param l level
 * @param x column
 * @param y row
 * @return tile number, 1 outside the map
 */
static int wall_tile(const level_t *l, int x, int y) {
  if (x < 0 || y < 0 || x >= l->map.width || y >= l->map.height)
    return 1;
  return l->map.walls[y * l->map.width + x];
}

/**
 * @brief Part of a span that can be seen from a sector
 *
 * @param s span
 * @param here sector of the viewer's side
 * @return bottom and top, the wrong way round when nothing is visible
 */
static Vector2 clip(span_t s, sector_t here) {
  return (Vector2){fmaxf(s.bottom, here.floor), fminf(s.top, here.ceil)};
}

/**
 * @brief Collect one side of a cell
 *
 * A floor that is higher here than next door belongs to the lower cell, so
 * each step is stored once, by the cell that sees it.
 *
 * @param l level
 * @param x column
 * @param y row
 * @param d direction
 * @return none
 */
static void side(const level_t *l, int x, int y, int d) {
  sectormap_t v = level_view(l);
  sector_t here = l->live[sector_id(&v, x, y)];
  int dx = DIRS[d][0], dy = DIRS[d][1], tile = wall_tile(l, x + dx, y + dy);
  span_t low = sector_lower(&v, x, y, dx, dy);
  span_t high = sector_upper(&v, x, y, dx, dy);
  stack(x, y, d, clip(low, here), tile), stack(x, y, d, clip(high, here), tile);
}

/**
 * @brief Collect the floor and the ceiling of one open cell
 *
 * @param l level
 * @param i cell index
 * @return none
 */
static void flats(const level_t *l, int i) {
  int x = i % l->map.width, y = i / l->map.width;
  sector_t s = l->live[l->map.cells[i]];
  if (l->map.cells[i] == 0 || s.ceil <= s.floor)
    return;
  flat(x, y, s.floor, l->map.floors[i], true);
  flat(x, y, s.ceil, l->map.ceilings[i], false);
}

/**
 * @brief Collect one cell with its four sides
 *
 * @param l level
 * @param i cell index
 * @return none
 */
static void cell(const level_t *l, int i) {
  if (l->map.cells[i] == 0)
    return;
  flats(l, i);
  for (int d = 0; d < 4; ++d)
    side(l, i % l->map.width, i / l->map.width, d);
}

/**
 * @brief Go through all cells and store what fits
 *
 * @param s shape
 * @param l level
 * @return none
 */
static void walk(shape_t *s, const level_t *l) {
  s->count = 0, out = s;
  for (int i = 0; i < l->map.width * l->map.height; ++i)
    cell(l, i);
}

/**
 * @brief Get memory for a number of corners
 *
 * @param s empty shape
 * @param n corners
 * @return false when there is not enough memory
 */
static bool reserve(shape_t *s, int n) {
  size_t count = (size_t)n;
  s->pos = malloc(count * sizeof(*s->pos));
  s->uv = malloc(count * sizeof(*s->uv));
  s->light = malloc(count * sizeof(*s->light));
  s->color = malloc(count * sizeof(*s->color)), s->capacity = n;
  return s->pos && s->uv && s->light && s->color;
}

bool shape_build(shape_t *s, const level_t *l) {
  walk(s, l);
  int n = s->count;
  if (n <= s->capacity)
    return true;
  shape_free(s);
  return reserve(s, n) ? walk(s, l), true : (shape_free(s), false);
}

void shape_light(shape_t *s, Vector3 eye) {
  for (int i = 0; i < s->count; ++i) {
    float d = Vector3Distance(s->pos[i], eye);
    unsigned char c = (unsigned char)(255.0f * s->light[i] * world_light(d));
    s->color[i] = (Color){c, c, c, 255};
  }
}

void shape_free(shape_t *s) {
  free(s->pos), free(s->uv), free(s->light), free(s->color);
  *s = (shape_t){0};
}
