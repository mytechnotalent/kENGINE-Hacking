/**
 * @file review.c
 * @brief Measures the game and compares it with an earlier measurement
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

#include "review.h"
#include "campaign.h"
#include "canvas.h"
#include "frametime.h"
#include "memuse.h"
#include "oldwalls.h"
#include "replay.h"
#include "sprites.h"
#include "stopwatch.h"
#include "world.h"
#include <stdio.h>
#include <string.h>

// Results that were kept. "make clean" deletes them.
#define BEFORE "build/before.txt"
// Difference that may be chance, in percent.
#define NOISE 15.0f

// Processor time of every frame in milliseconds.
static float work[REPLAY_MAX];
// Results of today.
static results_t today;

/**
 * @brief Whether a word stands on the command line
 *
 * @param argc number of words
 * @param argv words
 * @param word word to find
 * @return true when it is there
 */
static bool asked(int argc, char **argv, const char *word) {
  for (int i = 1; i < argc; ++i)
    if (strcmp(argv[i], word) == 0)
      return true;
  return false;
}

/**
 * @brief Play one step and draw it
 *
 * @param c command of the bot
 * @return milliseconds of the processor, without waiting for the card
 */
static float frame(const cmd_t *c) {
  double begin = watch_ms();
  sim_tick(replay_sim(), c), replay_draw();
  float ms = (float)(watch_ms() - begin);
  return canvas_wait(), ms;
}

/**
 * @brief Measure one level
 *
 * @param level number in the campaign
 * @return true when the bot finished it
 */
static bool measure(int level) {
  int n = 0;
  cmd_t c;
  for (bool ok = replay_load(level); ok && replay_think(&c); ++n)
    work[n] = frame(&c);
  results_add(&today, CAMPAIGN[level].name, pace_of(work, n).average);
  return replay_sim()->status == SIM_DONE;
}

/**
 * @brief Measure every level and the memory
 *
 * @param old true draws the walls as lesson 0xE4 did
 * @return true on success
 */
static bool measure_all(bool old) {
  bool ok = canvas_open() && world_load("assets/tiles.png") && sprites_load() &&
            old_load();
  replay_walls(old ? old_draw : world_draw);
  for (int i = 0; i < CAMPAIGN_COUNT && ok; ++i)
    ok = measure(i);
  return results_add(&today, "memory in MB", memuse_mb(memuse_peak())) && ok;
}

/**
 * @brief Print one result beside the earlier one
 *
 * @param before earlier results
 * @param r result of today
 * @return verdict
 */
static verdict_t print(const results_t *before, const result_t *r) {
  const result_t *old = results_find(before, r->name);
  verdict_t v = review(before, r, NOISE);
  float was = old != NULL ? old->value : 0.0f;
  printf("%-14s %9.4f %9.4f  %s\n", r->name, was, r->value, verdict_name(v));
  return v;
}

/**
 * @brief Print the results of today beside the earlier ones
 *
 * @param before earlier results
 * @return number of results that became worse
 */
static int print_all(const results_t *before) {
  int worse = 0;
  for (int i = 0; i < today.count; ++i)
    worse += print(before, &today.list[i]) == VERDICT_WORSE;
  return worse;
}

/**
 * @brief Compare with the results that were kept
 *
 * @param none
 * @return 0 when nothing became worse
 */
static int compare(void) {
  static results_t before;
  if (!results_load(&before, BEFORE))
    return puts("nothing to compare with: run \"make before\" first"), 1;
  puts("level             before       now  verdict");
  int worse = print_all(&before);
  return printf("%d of %d became worse\n", worse, today.count), worse > 0;
}

/**
 * @brief Measure, then keep or compare the results
 *
 * @param argc number of words
 * @param argv "save" keeps the results, "old" draws the walls the old way
 * @return 0 on success and when nothing became worse
 */
int main(int argc, char **argv) {
  if (!measure_all(asked(argc, argv, "old")))
    return puts("cannot measure"), 1;
  if (!asked(argc, argv, "save"))
    return compare();
  bool ok = results_save(&today, BEFORE);
  return puts(ok ? "kept in " BEFORE : "cannot write " BEFORE), !ok;
}
