/**
 * @file scene.c
 * @brief Draws Lantern Cave from above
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

#include "scene.h"
#include <stdlib.h>

// Rows above the cave for the points, and in all.
#define TOP_ROWS 2
#define ALL_ROWS (CAVE_ROWS + TOP_ROWS + 1)
// Cells around the player that are lit by the lantern.
#define GLOW 4

// Colors of rock and floor, near and far.
static const Color ROCK = {52, 44, 64, 255};
static const Color FLOOR_COLOR = {122, 98, 72, 255};
static const Color LAMP_FLOOR = {214, 168, 84, 255};

int scene_cell(int width, int height) {
  int across = width / (CAVE_COLS + 1), down = height / ALL_ROWS;
  return across < down ? across : down;
}

/**
 * @brief How bright a cell is
 *
 * @param c cave
 * @param at cell
 * @return 1 beside a lit lamp or the player, less farther away
 */
static float bright(const cave_t *c, cell_t at) {
  int far = abs(at.x - c->player.x) + abs(at.y - c->player.y);
  float near = 1.0f - (float)far / (float)(GLOW + 2);
  if (cave_light(c, at))
    return 1.0f;
  return near < 0.35f ? 0.35f : near;
}

/**
 * @brief Draw rock or floor
 *
 * @param c cave
 * @param at cell
 * @param x pixels from the left
 * @param y pixels from the top
 * @param size pixels of a cell
 * @return none
 */
static void draw_ground(const cave_t *c, cell_t at, int x, int y, int size) {
  Color k = cave_light(c, at) ? LAMP_FLOOR : FLOOR_COLOR;
  k = cave_open(c, at) ? k : ROCK;
  DrawRectangle(x, y, size, size, ColorBrightness(k, bright(c, at) - 1.0f));
}

/**
 * @brief Draw a shade: a dark body with two eyes
 *
 * @param x middle, pixels from the left
 * @param y middle, pixels from the top
 * @param r half the size of a cell
 * @return none
 */
static void draw_shade(int x, int y, float r) {
  DrawCircle(x, y, r * 0.8f, (Color){28, 14, 48, 255});
  DrawCircle(x - (int)(r * 0.3f), y, r * 0.16f, RED);
  DrawCircle(x + (int)(r * 0.3f), y, r * 0.16f, RED);
}

/**
 * @brief Draw a lamp or the way out
 *
 * @param mark letter from cave_mark
 * @param x middle, pixels from the left
 * @param y middle, pixels from the top
 * @param r half the size of a cell
 * @return none
 */
static void draw_place(char mark, int x, int y, float r) {
  Vector2 middle = {(float)x, (float)y};
  if (mark == 'o' || mark == 'O')
    DrawPoly(middle, 6, r * 0.6f, 0.0f, mark == 'O' ? YELLOW : GRAY);
  if (mark == '>')
    DrawPoly(middle, 3, r * 0.8f, 0.0f, SKYBLUE);
}

/**
 * @brief Draw the thing on a cell
 *
 * @param mark letter from cave_mark
 * @param x middle, pixels from the left
 * @param y middle, pixels from the top
 * @param r half the size of a cell
 * @return none
 */
static void draw_thing(char mark, int x, int y, float r) {
  draw_place(mark, x, y, r);
  if (mark == 'S')
    draw_shade(x, y, r);
  if (mark == '@')
    DrawCircle(x, y, r * 0.7f, ORANGE), DrawCircle(x, y, r * 0.35f, WHITE);
}

/**
 * @brief Draw every cell of a cave
 *
 * @param c cave
 * @param left pixels from the left
 * @param size pixels of a cell
 * @return none
 */
static void draw_cells(const cave_t *c, int left, int size) {
  for (int i = 0; i < CAVE_CELLS; ++i) {
    cell_t at = {i % CAVE_COLS, i / CAVE_COLS};
    int x = left + at.x * size, y = (at.y + TOP_ROWS) * size;
    draw_ground(c, at, x, y, size);
    draw_thing(cave_mark(c, at), x + size / 2, y + size / 2, (float)size / 2);
  }
}

// Text below the cave, one for every state.
static const char *const TEXTS[] = {
    [CAVE_PLAYING] = "Arrows walk, SPACE waits. Light every lamp, then go out.",
    [CAVE_WON] = "You are out! ENTER goes deeper.",
    [CAVE_DARK] = "The oil is used up. ENTER begins again.",
    [CAVE_CAUGHT] = "A shade caught you. ENTER begins again."};

/**
 * @brief The points and the oil in one line
 *
 * @param r run
 * @return text, good until it is asked for again
 */
static const char *numbers(const run_t *r) {
  return TextFormat("Depth %d   Oil %d   Lamps left %d   Score %d   Best %d",
                    r->depth, r->cave.oil, cave_left(&r->cave), r->score,
                    r->best);
}

void scene_draw(const run_t *r, int width, int height) {
  int size = scene_cell(width, height), text = size * 2 / 3;
  int left = (width - CAVE_COLS * size) / 2;
  draw_cells(&r->cave, left, size);
  DrawText(numbers(r), left, size, text, r->cave.oil < 15 ? RED : RAYWHITE);
  DrawText(TEXTS[r->cave.end], left, height - size, text, LIGHTGRAY);
}
