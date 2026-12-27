/**
 * @file lantern.c
 * @brief The program Lantern Cave: window, keys and commands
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

#include "lantern.h"
#include "dig.h"
#include "guide.h"
#include "scene.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// File for the best score, in the user folder of this game.
#define BEST_FILE "best.dat"
// Caves that --check plays.
#define CAVES 50

// The run, too large to live on the stack of a function.
static run_t run;

/**
 * @brief Whether a key was pressed, or is held long enough to repeat
 *
 * @param key key
 * @param other second key for the same step
 * @return 1 or 0
 */
static int hit(int key, int other) {
  return IsKeyPressed(key) || IsKeyPressedRepeat(key) || IsKeyPressed(other) ||
         IsKeyPressedRepeat(other);
}

/**
 * @brief Read the keys and play a turn when one was asked for
 *
 * @param none
 * @return none
 */
static void control(void) {
  int dx = hit(KEY_RIGHT, KEY_D) - hit(KEY_LEFT, KEY_A);
  int dy = dx != 0 ? 0 : hit(KEY_DOWN, KEY_S) - hit(KEY_UP, KEY_W);
  if (dx != 0 || dy != 0 || IsKeyPressed(KEY_SPACE))
    run_turn(&run, dx, dy);
  if (IsKeyPressed(KEY_ENTER))
    run_save(&run, paths_user(BEST_FILE)), run_next(&run, (unsigned)time(NULL));
}

/**
 * @brief Draw one picture
 *
 * @param none
 * @return none
 */
static void draw(void) {
  BeginDrawing();
  ClearBackground(BLACK);
  scene_draw(&run, GetScreenWidth(), GetScreenHeight());
  EndDrawing();
}

/**
 * @brief Open the window and show the icon
 *
 * @param none
 * @return none
 */
static void open_window(void) {
  SetConfigFlags(FLAG_VSYNC_HINT);
  InitWindow(1100, 780, "Lantern Cave"), SetTargetFPS(60);
  appicon_set("assets/icon.png");
}

/**
 * @brief Play in a window
 *
 * @param none
 * @return exit code
 */
static int play(void) {
  open_window();
  run_load(&run, paths_user(BEST_FILE)), run_start(&run, (unsigned)time(NULL));
  for (; !WindowShouldClose(); draw())
    control();
  return CloseWindow(), run_save(&run, paths_user(BEST_FILE)) ? 0 : 1;
}

/**
 * @brief Let the guide play caves of growing depth, without a window
 *
 * @param none
 * @return exit code, 0 when it won every one
 */
static int check(void) {
  int won = 0, turns, sum = 0;
  for (int i = 0; i < CAVES; ++i, sum += turns) {
    dig_cave(&run.cave, (unsigned)i, 1 + i % 8);
    won += guide_wins(&run.cave, &turns);
  }
  return printf("lantern: %d caves won in %d turns\n", won, sum), won != CAVES;
}

/**
 * @brief Print a cave
 *
 * @param seed number of the run
 * @param depth level, at least 1
 * @return exit code
 */
static int show(int seed, int depth) {
  dig_cave(&run.cave, (unsigned)seed, depth < 1 ? 1 : depth);
  for (int i = 0; i < CAVE_CELLS; ++i)
    printf("%c%s", cave_mark(&run.cave, (cell_t){i % CAVE_COLS, i / CAVE_COLS}),
           (i + 1) % CAVE_COLS == 0 ? "\n" : "");
  return 0;
}

int lantern_run(int argc, char **argv) {
  const char *word = argc > 1 ? argv[1] : "";
  SetTraceLogLevel(LOG_WARNING);
  paths_app("Lantern Cave", "assets/icon.png"), paths_start();
  if (strcmp(word, "--show") == 0 && argc == 4)
    return show(atoi(argv[2]), atoi(argv[3]));
  return strcmp(word, "--check") == 0 ? check() : play();
}
