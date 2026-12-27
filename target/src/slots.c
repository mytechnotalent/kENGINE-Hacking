/**
 * @file slots.c
 * @brief A list of the save slots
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

#include "slots.h"
#include "paths.h"
#include "raylib.h"
#include "savegame.h"

// Run and level of the slot that is being read.
static flow_t flow;
static sim_t sim;

/**
 * @brief Print the game that was read
 *
 * @param out receives the end of the line
 * @return none
 */
static void print_game(FILE *out) {
  const char *name = campaign_now()->stages[flow.level].name;
  fprintf(out, "%s, %d steps, %d kills\n", name, sim.tick, sim.tally.kills);
}

/**
 * @brief Print one slot
 *
 * @param slot number from 0
 * @param out receives the line
 * @return 1 for a file that cannot be loaded, otherwise 0
 */
static int print_slot(int slot, FILE *out) {
  const char *path = paths_user(save_path(slot));
  bool there = FileExists(path), ok = save_read(path, &flow, &sim);
  fprintf(out, "slot %d: ", slot + 1);
  ok ? print_game(out) : (void)fprintf(out, "%s\n", save_problem());
  return there && !ok;
}

int slots_report(FILE *out) {
  int bad = 0;
  for (int i = 0; i < SAVE_SLOTS; ++i)
    bad += print_slot(i, out);
  return bad;
}
