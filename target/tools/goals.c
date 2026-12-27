/**
 * @file goals.c
 * @brief Checks every limit while the bot plays the whole campaign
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

#include "goals.h"
#include "audio.h"
#include "campaign.h"
#include "canvas.h"
#include "frametime.h"
#include "hud.h"
#include "memuse.h"
#include "polish_draw.h"
#include "replay.h"
#include "sprites.h"
#include "stopwatch.h"
#include "world.h"
#include <math.h>
#include <stdio.h>

// Work of every frame of a level in milliseconds.
static float work[REPLAY_MAX];
// Largest value of every goal so far.
static float worst[GOAL_COUNT];

/**
 * @brief Remember a value when it is the largest one
 *
 * @param id goal
 * @param value measured value
 * @return none
 */
static void note(goal_id_t id, float value) {
  worst[id] = fmaxf(worst[id], value);
}

/**
 * @brief Load pictures and sounds as the game does
 *
 * @param none
 * @return true on success
 */
static bool start(void) {
  double begin = watch_ms();
  bool ok = audio_load() && polish_load();
  ok = world_load("assets/tiles.png") && sprites_load() && hud_load() && ok;
  note(GOAL_START, (float)(watch_ms() - begin));
  return ok && replay_load(0) && (replay_draw(), canvas_wait(), true);
}

/**
 * @brief Play one step and draw it
 *
 * @param c command of the bot
 * @return milliseconds of work
 */
static float frame(const cmd_t *c) {
  double begin = watch_ms();
  sim_tick(replay_sim(), c), replay_draw(), canvas_wait();
  return (float)(watch_ms() - begin);
}

/**
 * @brief Load a level and note how long it took
 *
 * @param level number in the campaign
 * @return true on success
 */
static bool load(int level) {
  double begin = watch_ms();
  bool ok = replay_load(level);
  return note(GOAL_LEVEL, (float)(watch_ms() - begin)), ok;
}

/**
 * @brief Note the frames of one level
 *
 * @param p what the frame times say
 * @return none
 */
static void judge(pace_t p) {
  note(GOAL_WORK, p.slow), note(GOAL_JERK, p.worst);
}

/**
 * @brief Load a level and let the bot play it
 *
 * @param level number in the campaign
 * @return true when the bot finished it
 */
static bool play(int level) {
  int n = 0;
  cmd_t c;
  for (bool ok = load(level); ok && replay_think(&c); ++n)
    work[n] = frame(&c);
  return judge(pace_of(work, n)), replay_sim()->status == SIM_DONE;
}

/**
 * @brief Print one goal
 *
 * @param id goal
 * @param value largest measured value
 * @return true when it is met
 */
static bool print(goal_id_t id, float value) {
  const goal_t *g = &GOALS[id];
  printf("%-20s %8.2f of %6.1f %s, %5.1f%%", g->name, value, g->limit, g->unit,
         goal_used(id, value));
  return puts(goal_met(id, value) ? "  met" : "  MISSED"), goal_met(id, value);
}

/**
 * @brief Print all goals
 *
 * @param none
 * @return true when all are met
 */
static bool report(void) {
  bool ok = true;
  for (int i = 0; i < GOAL_COUNT; ++i)
    ok = print((goal_id_t)i, worst[i]) && ok;
  return ok;
}

/**
 * @brief Play the campaign and judge it
 *
 * @param none
 * @return 0 when every goal is met
 */
int main(void) {
  bool ok = canvas_open() && start();
  for (int i = 0; i < CAMPAIGN_COUNT && ok; ++i)
    ok = play(i);
  note(GOAL_MEMORY, memuse_mb(memuse_peak()));
  ok = report() && ok, audio_unload();
  return puts(ok ? "every goal is met" : "not good enough"), !ok;
}
