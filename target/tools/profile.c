/**
 * @file profile.c
 * @brief Shows which zone needs the time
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
#include "prof.h"
#include "replay.h"
#include "sprites.h"
#include "stopwatch.h"
#include "world.h"
#include <stdio.h>

// Level with the longest frames, counted from 0.
#define LEVEL 3
// Visits of an empty zone, to measure the profiler itself.
#define EMPTY 1000000

/**
 * @brief Play one step
 *
 * @param c command of the bot
 * @return milliseconds
 */
static double step(const cmd_t *c) {
  double start = watch_ms();
  sim_tick(replay_sim(), c);
  return watch_ms() - start;
}

/**
 * @brief Let the bot play a level and draw every step
 *
 * @param level number in the campaign
 * @param draw false plays without pictures
 * @return milliseconds for all steps, without the thinking of the bot
 */
static double play(int level, bool draw) {
  double total = 0.0;
  cmd_t c;
  for (bool ok = replay_load(level); ok && replay_think(&c);)
    total += step(&c), draw ? replay_draw(), canvas_wait() : (void)0;
  return total;
}

/**
 * @brief Own time of all zones together
 *
 * @param none
 * @return milliseconds
 */
static double all_own(void) {
  double all = 0.0;
  for (int i = 0; i < prof_count(); ++i)
    all += prof_zone(i).total - prof_zone(i).inner;
  return all;
}

/**
 * @brief Print one zone
 *
 * @param z zone
 * @param all own time of all zones
 * @return none
 */
static void print(zone_t z, double all) {
  double own = prof_own(&z), frames = replay_sim()->tick;
  printf("%-10s %6d %10.4f %10.4f %6.1f%%\n", z.name, z.calls, z.total / frames,
         own / frames, 100.0 * own / all);
}

/**
 * @brief Print all zones
 *
 * @param none
 * @return none
 */
static void report(void) {
  double all = all_own();
  puts("zone        calls      total        own   share");
  for (int i = 0; i < prof_count(); ++i)
    print(prof_zone(i), all);
}

/**
 * @brief Measure what one visit of a zone costs
 *
 * @param on true with the profiler switched on
 * @return nanoseconds
 */
static double cost(bool on) {
  prof_enable(on);
  double start = watch_ms();
  for (int i = 0; i < EMPTY; ++i)
    prof_begin("empty"), prof_end();
  return (watch_ms() - start) * 1000000.0 / EMPTY;
}

/**
 * @brief Compare the simulation with and without the profiler
 *
 * @param level number in the campaign
 * @return none
 */
static void compare(int level) {
  prof_enable(false);
  double off = play(level, false) / replay_sim()->tick;
  prof_enable(true);
  double on = play(level, false) / replay_sim()->tick;
  printf("one step: %.4f ms without, %.4f ms with the profiler\n", off, on);
  printf("one visit: %.1f ns off, %.1f ns on\n", cost(false), cost(true));
}

/**
 * @brief Profile the level with the longest frames
 *
 * @param none
 * @return 0 on success
 */
int main(void) {
  bool ok = canvas_open() && world_load("assets/tiles.png") && sprites_load();
  ok = ok && replay_load(LEVEL), replay_draw(), canvas_wait();
  prof_enable(true), play(LEVEL, true);
  printf("%s, %d frames, milliseconds per frame\n", CAMPAIGN[LEVEL].name,
         replay_sim()->tick);
  return report(), compare(LEVEL), !ok;
}
