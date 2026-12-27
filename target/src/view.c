/**
 * @file view.c
 * @brief The picture of the running game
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

#include "view.h"
#include "hud.h"
#include "raymath.h"
#include "sprites.h"
#include "world.h"

Camera3D view_camera(const sim_t *s, Vector3 from, float alpha, float angle) {
  Vector3 eye = Vector3Lerp(from, sim_eye(s), alpha);
  return (Camera3D){.position = eye,
                    .target = Vector3Add(eye, sim_look(s)),
                    .up = {0.0f, 1.0f, 0.0f},
                    .fovy = angle,
                    .projection = CAMERA_PERSPECTIVE};
}

void view_draw(const sim_t *s, Camera3D c) {
  BeginMode3D(c);
  world_draw(&s->level, c.position);
  sprites_draw(s, c.position);
  EndMode3D();
  hud_draw(s);
}
