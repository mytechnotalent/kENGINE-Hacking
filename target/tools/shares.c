/**
 * @file shares.c
 * @brief Measures the parts of a frame while the bot plays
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

#include "budget.h"
#include "campaign.h"
#include "canvas.h"
#include "frametime.h"
#include "replay.h"
#include "sprites.h"
#include "stopwatch.h"
#include "world.h"
#include <math.h>
#include <stdio.h>

// Most steps the game takes in one frame.
#define STEPS 5

// Times per part in milliseconds, and their sum.
static float part[PART_COUNT][REPLAY_MAX], work[REPLAY_MAX];
// Slowest simulation step of all levels.
static float slowest;

/**
 * @brief Play and draw one step, and measure its parts
 *
 * @param c command of the bot
 * @return times of the parts, PART_WAIT is the waiting for the graphics card
 */
static budget_t frame(const cmd_t *c) {
  budget_t b;
  budget_start(&b, watch_ms()), sim_tick(replay_sim(), c);
  budget_end(&b, PART_UPDATE, watch_ms()), replay_draw();
  budget_end(&b, PART_DRAW, watch_ms()), canvas_wait();
  return budget_end(&b, PART_WAIT, watch_ms()), b;
}

/**
 * @brief Store the parts of one frame
 *
 * @param n frame number
 * @param b times of the parts
 * @return none
 */
static void store(int n, budget_t b) {
  for (int i = 0; i < PART_COUNT; ++i)
    part[i][n] = b.ms[i];
  work[n] = budget_work(&b) + b.ms[PART_WAIT];
  slowest = fmaxf(slowest, b.ms[PART_UPDATE]);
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
    store(n, frame(&c));
  return n;
}

/**
 * @brief Print a time and the share of the budget it needs
 *
 * @param ms milliseconds
 * @return none
 */
static void shares(float ms) {
  float slow = budget_share(ms, 60), fast = budget_share(ms, 240);
  printf(" %7.4f %6.1f%% %6.1f%%\n", ms, slow, fast);
}

/**
 * @brief Measure one level, print every part and the shares
 *
 * @param level number in the campaign
 * @return true when the bot finished it
 */
static bool measure(int level) {
  int n = play(level);
  printf("%-14s", CAMPAIGN[level].name);
  for (int i = 0; i < PART_COUNT; ++i)
    printf(" %7.4f", pace_of(part[i], n).average);
  shares(pace_of(work, n).slow);
  return replay_sim()->status == SIM_DONE;
}

/**
 * @brief Print what the most expensive catching up costs
 *
 * @param none
 * @return none
 */
static void catch_up(void) {
  printf("slowest step %.4f ms, %d are %.1f%% of a frame\n", slowest, STEPS,
         budget_share(STEPS * slowest, 60));
}

/**
 * @brief Print the parts of all levels and the most expensive catching up
 *
 * @param none
 * @return 0 on success
 */
int main(void) {
  puts("level             step    draw    card    slow   of 60  of 240");
  bool ok = canvas_open() && world_load("assets/tiles.png") && sprites_load();
  for (int i = 0; i < CAMPAIGN_COUNT && ok; ++i)
    ok = measure(i);
  return catch_up(), !ok;
}
