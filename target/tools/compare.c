/**
 * @file compare.c
 * @brief Compares the old and the new way to draw a level, pixel by pixel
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

#include "campaign.h"
#include "canvas.h"
#include "frametime.h"
#include "oldwalls.h"
#include "replay.h"
#include "rlgl.h"
#include "stopwatch.h"
#include "view.h"
#include "world.h"
#include <stdio.h>
#include <string.h>

// Every how many frames the pictures are compared.
#define EVERY 20
// View angle of the game in degrees.
#define ANGLE 75.0f
// Ways to draw.
#define WAYS 2

// Milliseconds per way and frame.
static float ms[WAYS][REPLAY_MAX];
// Pictures compared, and pixels that differ.
static int compared, wrong;

// The old way and the new way.
static void (*const DRAW[WAYS])(const level_t *, Vector3) = {old_draw,
                                                             world_draw};

/**
 * @brief Draw the walls in one way
 *
 * @param way number of the way
 * @return milliseconds of the processor, without the graphics card
 */
static float draw(int way) {
  const sim_t *s = replay_sim();
  Camera3D c = view_camera(s, sim_eye(s), 1.0f, ANGLE);
  double start = (canvas_begin(c), watch_ms());
  DRAW[way](&s->level, c.position), rlDrawRenderBatchActive();
  start = watch_ms() - start;
  return canvas_end(), canvas_wait(), (float)start;
}

/**
 * @brief Count the pixels that differ
 *
 * @param a first picture
 * @param b second picture of the same size
 * @return number of pixels
 */
static int differ(Image a, Image b) {
  const Color *x = a.data, *y = b.data;
  int n = 0;
  for (int i = 0; i < a.width * a.height; ++i)
    n += memcmp(&x[i], &y[i], sizeof(Color)) != 0;
  return n;
}

/**
 * @brief Draw the old and the new way and compare the pictures
 *
 * @param none
 * @return none
 */
static void check(void) {
  draw(0);
  Image a = canvas_copy();
  draw(WAYS - 1);
  Image b = canvas_copy();
  wrong += differ(a, b), ++compared;
  UnloadImage(a), UnloadImage(b);
}

/**
 * @brief Play one step and draw it in all ways
 *
 * @param n frame number
 * @param c command of the bot
 * @return none
 */
static void frame(int n, const cmd_t *c) {
  sim_tick(replay_sim(), c);
  for (int i = 0; i < WAYS; ++i)
    ms[i][n] = draw(i);
  if (n % EVERY == 0)
    check();
}

/**
 * @brief Let the bot play a level
 *
 * @param level number in the campaign
 * @return number of frames
 */
static int play(int level) {
  int n = 0;
  cmd_t c;
  for (bool ok = replay_load(level); ok && replay_think(&c); ++n)
    frame(n, &c);
  return n;
}

/**
 * @brief Compare one level and print average and slow time of every way
 *
 * @param level number in the campaign
 * @return none
 */
static void measure(int level) {
  int n = play(level);
  printf("%-14s %6d ", CAMPAIGN[level].name, world_corners() / 3);
  for (int i = 0; i < WAYS; ++i) {
    pace_t p = pace_of(ms[i], n);
    printf("  %8.4f %6.4f%s", p.average, p.slow, i < WAYS - 1 ? " " : "\n");
  }
}

/**
 * @brief Compare all levels
 *
 * @param none
 * @return 0 when every picture is the same
 */
int main(void) {
  bool ok = canvas_open() && world_load("assets/tiles.png") && old_load();
  puts("level        triangles   old way   slow     new way   slow");
  for (int i = 0; i < CAMPAIGN_COUNT && ok; ++i)
    measure(i);
  printf("%d pictures compared, %d pixels differ\n", compared, wrong);
  return !ok || wrong > 0;
}
