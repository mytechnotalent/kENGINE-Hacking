/**
 * @file tape.c
 * @brief Recording and watching in the game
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

#include "tape.h"

/**
 * @brief What the tape does
 */
typedef enum {
  TAPE_OFF,    // Nothing.
  TAPE_RECORD, // It takes down every command.
  TAPE_WATCH,  // It gives the commands.
} tape_mode_t;

// The demo, and what happens to it.
static demo_t demo;
static tape_mode_t mode;
// Campaign that was chosen before a demo.
static const campaign_t *before;

void tape_record(const flow_t *f) {
  tape_off(), demo_start(&demo, f), mode = TAPE_RECORD;
}

demo_state_t tape_watch(const char *path, flow_t *f, sim_t *s) {
  tape_off(), before = campaign_now();
  demo_state_t state = demo_load(&demo, path);
  state = state == DEMO_OK ? demo_enter(&demo, f, s) : state;
  mode = state == DEMO_OK ? TAPE_WATCH : TAPE_OFF;
  return state;
}

void tape_off(void) {
  if (mode == TAPE_WATCH)
    campaign_use(before);
  mode = TAPE_OFF;
}

bool tape_watching(void) { return mode == TAPE_WATCH; }

bool tape_over(void) { return demo.step >= demo.head.steps; }

bool tape_step(cmd_t *c) {
  if (mode == TAPE_WATCH)
    return demo_next(&demo, c);
  if (mode == TAPE_RECORD && !demo_add(&demo, c))
    tape_off();
  return true;
}

/**
 * @brief How a demo that was watched has ended
 *
 * @param s simulation
 * @return text for the player
 */
static const char *verdict(const sim_t *s) {
  if (!tape_over())
    return "The demo was stopped";
  return demo_same(&demo, s) ? "The demo has ended" : "It ended differently!";
}

const char *tape_end(const sim_t *s, const char *path) {
  const char *text = mode == TAPE_WATCH ? verdict(s) : "";
  if (mode == TAPE_RECORD)
    demo_save(&demo, s, path);
  return tape_off(), text;
}

// Run and level of a demo without a window.
static flow_t flow;
static sim_t sim;

/**
 * @brief Print where a demo ended
 *
 * @param out receives the lines
 * @return true when it ended exactly as recorded
 */
static bool print_end(FILE *out) {
  bool same = demo_same(&demo, &sim);
  fprintf(out, "level %d, skill %d: %d steps, %d kills, %d health\n",
          flow.level + 1, flow.skill, sim.tick, sim.tally.kills,
          (int)sim.player.health.hp);
  return fprintf(out, "demo: %s\n", tape_end(&sim, "")), same;
}

bool tape_report(const char *path, FILE *out) {
  demo_state_t state = tape_watch(path, &flow, &sim);
  if (state != DEMO_OK)
    return fprintf(out, "demo: %s\n", demo_text(state)), false;
  for (cmd_t c; tape_step(&c);)
    sim_tick(&sim, &c);
  return print_end(out);
}
