/**
 * @file botdemo.c
 * @brief Lets the bot play a level and records it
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

#include "bot.h"
#include "raylib.h"
#include "tape.h"
#include <stdlib.h>

// Longest level, ten minutes.
#define STEPS_MAX (10 * 60 * 60)

// Run, level and player.
static flow_t flow;
static sim_t sim;
static bot_t bot;

/**
 * @brief Let the bot play one step while the tape records
 *
 * @param none
 * @return true while the level goes on
 */
static bool play_step(void) {
  cmd_t c = bot_think(&bot, &sim);
  tape_step(&c), sim_tick(&sim, &c);
  return sim.status == SIM_PLAYING && sim.tick < STEPS_MAX;
}

/**
 * @brief Record one level of the campaign
 *
 * @param path file for the demo
 * @return true when the bot reached the exit
 */
static bool record(const char *path) {
  bot = (bot_t){0}, tape_record(&flow);
  if (!flow_enter(&flow, &sim))
    return false;
  while (play_step())
    ;
  return tape_end(&sim, path), sim.status == SIM_DONE;
}

/**
 * @brief Play up to a level, and keep the demo of the last one
 *
 * @param argc number of words on the command line
 * @param argv program, file, and number of the level from 1
 * @return exit code
 */
int main(int argc, char **argv) {
  const char *path = argc > 1 ? argv[1] : "build/bot.dem";
  int last = argc > 2 ? atoi(argv[2]) : 1;
  SetTraceLogLevel(LOG_WARNING), flow_new(&flow, 1);
  while (flow.level < last && record(path))
    flow_finish(&flow, &sim);
  return printf("botdemo: %d steps\n", sim.tick), flow.level != last;
}
