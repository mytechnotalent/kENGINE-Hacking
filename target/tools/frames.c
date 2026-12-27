/**
 * @file frames.c
 * @brief Measures the work of every frame while the bot plays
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
#include "replay.h"
#include "sprites.h"
#include "stopwatch.h"
#include "world.h"
#include <stdio.h>

// Frame whose picture gets a checksum.
#define SAMPLE 600

// Work of every frame in milliseconds.
static float work[REPLAY_MAX];

/**
 * @brief Draw a picture and wait until it is complete
 *
 * @param none
 * @return none
 */
static void picture(void) { replay_draw(), canvas_wait(); }

/**
 * @brief Play one step and draw it
 *
 * @param c command of the bot
 * @return milliseconds of work
 */
static float frame(const cmd_t *c) {
  double start = watch_ms();
  sim_tick(replay_sim(), c), picture();
  return (float)(watch_ms() - start);
}

/**
 * @brief Let the bot play a level
 *
 * The thinking of the bot is not counted, because a person needs none of it.
 *
 * @param level number in the campaign
 * @param crc receives the checksum of the picture at frame SAMPLE
 * @return number of frames
 */
static int play(int level, uint32_t *crc) {
  int n = 0;
  cmd_t c;
  for (bool ok = replay_load(level); ok && replay_think(&c); ++n)
    work[n] = frame(&c), *crc = n == SAMPLE ? canvas_crc() : *crc;
  return n;
}

/**
 * @brief Measure one level and print a row
 *
 * @param level number in the campaign
 * @return true when the bot finished it
 */
static bool measure(int level) {
  uint32_t crc = 0;
  int n = play(level, &crc);
  pace_t p = pace_of(work, n);
  printf("%-14s %6d %8.2f %8.2f %8.2f   %08x\n", CAMPAIGN[level].name, n,
         p.average, p.slow, p.worst, (unsigned)crc);
  return replay_sim()->status == SIM_DONE;
}

/**
 * @brief Draw the first picture, which is slower than all others
 *
 * @param none
 * @return true when the level could be drawn
 */
static bool warm_up(void) {
  if (!canvas_open() || !world_load("assets/tiles.png") || !sprites_load() ||
      !replay_load(0))
    return false;
  double start = watch_ms();
  picture();
  return printf("first picture: %.1f ms\n", watch_ms() - start) > 0;
}

/**
 * @brief Measure all levels
 *
 * @param none
 * @return 0 on success
 */
int main(void) {
  bool ok = warm_up();
  puts("level          frames  average     slow    worst   picture");
  for (int i = 0; i < CAMPAIGN_COUNT && ok; ++i)
    ok = measure(i);
  return puts(ok ? "all times in milliseconds" : "cannot measure"), !ok;
}
