/**
 * @file replay.c
 * @brief The bot plays the campaign for a measurement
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

#include "replay.h"
#include "bot.h"
#include "campaign.h"
#include "canvas.h"
#include "prof.h"
#include "rlgl.h"
#include "sprites.h"
#include "view.h"
#include "world.h"
#include <string.h>

// View angle of the game in degrees.
#define ANGLE 75.0f

// Level in play.
static sim_t sim;
// Player.
static bot_t bot;
// Draws the walls.
static void (*walls)(const level_t *, Vector3) = world_draw;

bool replay_load(int level) {
  memset(&bot, 0, sizeof(bot));
  return sim_load(&sim, CAMPAIGN[level].file, 1);
}

bool replay_think(cmd_t *c) {
  bool on = sim.status == SIM_PLAYING && sim.tick < REPLAY_MAX;
  *c = on ? bot_think(&bot, &sim) : (cmd_t){0};
  return on;
}

sim_t *replay_sim(void) { return &sim; }

void replay_walls(void (*draw)(const level_t *, Vector3)) { walls = draw; }

void replay_draw(void) {
  Camera3D c = view_camera(&sim, sim_eye(&sim), 1.0f, ANGLE);
  canvas_begin(c), prof_begin("walls");
  walls(&sim.level, c.position), rlDrawRenderBatchActive();
  prof_next("sprites"), sprites_draw(&sim, c.position);
  rlDrawRenderBatchActive(), prof_end();
  canvas_end();
}
