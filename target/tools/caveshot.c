/**
 * @file caveshot.c
 * @brief Draws Lantern Cave into a picture file, without a window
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

#include "canvas.h"
#include "guide.h"
#include "rlgl.h"
#include "scene.h"
#include <stdio.h>

// Turns the guide plays before the picture is taken.
#define TURNS 24

// raylib loads its letters when it opens a window. There is no window here, so
// the tool calls the same function itself; raylib.h does not list it.
extern void LoadFontDefault(void);

// The run in the picture.
static run_t run;

/**
 * @brief Let the guide play the first turns
 *
 * @param none
 * @return none
 */
static void play(void) {
  run_start(&run, 7);
  for (int i = 0; i < TURNS; ++i) {
    cell_t s = guide_step(&run.cave);
    run_turn(&run, s.x, s.y);
  }
}

/**
 * @brief Draw the run as the program does
 *
 * @param none
 * @return none
 */
static void draw(void) {
  canvas_begin((Camera3D){.position = {0, 0, 1}, .up = {0, 1, 0}, .fovy = 60});
  EndMode3D();
  scene_draw(&run, CANVAS_W, CANVAS_H_PX);
  EndTextureMode();
}

/**
 * @brief Write the picture into a file
 *
 * @param path file
 * @return true on success
 */
static bool keep(const char *path) {
  Image picture = canvas_copy();
  bool ok = ExportImage(picture, path);
  return UnloadImage(picture), ok;
}

int main(void) {
  if (!canvas_open())
    return 1;
  LoadFontDefault(), play(), draw();
  bool ok = keep("build/cave.png");
  printf("caveshot: build/cave.png %s\n", ok ? "written" : "FAILED");
  return ok ? 0 : 1;
}
