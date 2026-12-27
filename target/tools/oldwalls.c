/**
 * @file oldwalls.c
 * @brief The drawing of the walls from lesson 0xE4, to compare with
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

#include "oldwalls.h"
#include "raymath.h"
#include "rlgl.h"
#include "world.h"
#include <math.h>

// Tiles per row and column of the picture.
#define TILES 4
// Half a texel of the 512 pixel picture, keeps neighbors from bleeding in.
#define INSET (0.5f / 512.0f)

// Neighbor steps, and the two corners of the cell side they cross.
static const int DIRS[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
static const int SIDES[4][4] = {
    {1, 0, 1, 1}, {0, 1, 0, 0}, {1, 1, 0, 1}, {0, 0, 1, 0}};
// Brightness of the four wall directions, so that corners stand out.
static const float FACING[4] = {0.8f, 0.8f, 1.0f, 1.0f};
// Corners of a wall piece: left or right end, bottom or top.
static const int AT[4][2] = {{0, 0}, {1, 0}, {1, 1}, {0, 1}};
// Tile picture.
static Texture2D tiles;
// Viewer of the current frame.
static Vector3 viewer;

bool old_load(void) {
  tiles = LoadTexture("assets/tiles.png");
  SetTextureFilter(tiles, TEXTURE_FILTER_POINT);
  return tiles.id != 0;
}

/**
 * @brief Send one corner to the graphics card
 *
 * @param p position
 * @param tile tile number from 1
 * @param uv place inside the tile, 0 to 1
 * @param light brightness before distance
 * @return none
 */
static void corner(Vector3 p, int tile, Vector2 uv, float light) {
  float c = 255.0f * light * world_light(Vector3Distance(p, viewer));
  float size = 1.0f / TILES - 2.0f * INSET;
  float u = (float)((tile - 1) % TILES) / TILES + INSET + uv.x * size;
  float v = (float)((tile - 1) / TILES) / TILES + INSET + uv.y * size;
  rlColor4ub((unsigned char)c, (unsigned char)c, (unsigned char)c, 255);
  rlTexCoord2f(u, v), rlVertex3f(p.x, p.y, p.z);
}

/**
 * @brief Draw the floor or ceiling of one cell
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
    corner((Vector3){(float)x + a.x, h, (float)y + a.y}, tile, a, 0.9f);
  }
}

/**
 * @brief Draw one wall piece, at most one unit tall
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
    Vector3 p = {(float)(x + side[0]), h, (float)(y + side[1])};
    corner(p, tile, (Vector2){(float)AT[i][0], 1.0f - h + span.x}, FACING[d]);
  }
}

/**
 * @brief Draw a wall span as a stack of pieces
 *
 * @param x column
 * @param y row
 * @param d direction
 * @param s bottom and top, nothing is drawn when they are the wrong way round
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
 * @brief Draw one side of a cell
 *
 * A floor that is higher here than next door belongs to the lower cell, so
 * each step is drawn once, by the cell that sees it.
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
 * @brief Draw the floor and the ceiling of one open cell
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
 * @brief Draw one cell with its four sides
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

void old_draw(const level_t *l, Vector3 eye) {
  viewer = eye;
  rlSetTexture(tiles.id), rlBegin(RL_QUADS);
  for (int i = 0; i < l->map.width * l->map.height; ++i)
    cell(l, i);
  rlEnd(), rlSetTexture(0);
}
