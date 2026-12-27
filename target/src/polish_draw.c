/**
 * @file polish_draw.c
 * @brief Draw and hear the effects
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

#include "polish_draw.h"
#include "mods.h"

// Side of a new spark in units.
#define SPARK_SIZE 0.03f
// The flashes never cover more than this part of the picture.
#define RED_COVER 0.45f
#define WHITE_COVER 0.6f

// Sound of one foot.
static Sound foot;

bool polish_load(void) {
  foot = LoadSound(mods_file("assets/sfx/step.ogg"));
  return IsSoundValid(foot);
}

void polish_unload(void) { UnloadSound(foot); }

void polish_volume(int volume) { SetSoundVolume(foot, (float)volume / 10.0f); }

void polish_sound(const polish_t *p) {
  if (p->footstep)
    PlaySound(foot);
}

void polish_sparks(const polish_t *p) {
  for (const spark_t *k = p->sparks; k < p->sparks + SPARK_MAX; ++k) {
    float part = k->life / SPARK_TIME, size = part * SPARK_SIZE;
    if (part > 0.0f)
      DrawCube(k->pos, size, size, size, ColorLerp(RED, YELLOW, part));
  }
}

void polish_flash(const polish_t *p) {
  int w = GetScreenWidth(), h = GetScreenHeight();
  DrawRectangle(0, 0, w, h, Fade(RED, p->red * RED_COVER));
  DrawRectangle(0, 0, w, h, Fade(WHITE, p->white * WHITE_COVER));
}
