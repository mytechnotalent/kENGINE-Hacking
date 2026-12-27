/**
 * @file menu.c
 * @brief A list the player can pick from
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

#include "menu.h"
#include "raylib.h"

// Window height the sizes below are made for.
#define BASE_HEIGHT 720.0f

int menu_move(int pick, int count, int step) {
  return count <= 0 ? 0 : (pick + step + count) % count;
}

/**
 * @brief A size in pixels for the current window
 *
 * @param size size in a window 720 pixels high
 * @return pixels
 */
static int px(float size) {
  return (int)(size * (float)GetScreenHeight() / BASE_HEIGHT);
}

/**
 * @brief Draw text in the middle of the screen
 *
 * @param text text
 * @param y pixels from the top
 * @param size letter height in pixels
 * @param c color
 * @return none
 */
static void centered(const char *text, int y, int size, Color c) {
  DrawText(text, (GetScreenWidth() - MeasureText(text, size)) / 2, y, size, c);
}

void menu_title(const char *title) {
  DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(BLACK, 0.75f));
  centered(title, px(90), px(64), GOLD);
}

void menu_row(int row, const char *text, const char *value, int picked) {
  int y = px(220.0f + (float)row * 44.0f);
  int left = GetScreenWidth() / 2 - px(230);
  Color c = picked ? RAYWHITE : GRAY;
  DrawText(picked ? ">" : "", left - px(34), y, px(30), GOLD);
  DrawText(text, left, y, px(30), c);
  DrawText(value, left + px(320), y, px(30), c);
}

void menu_note(float at, const char *text) {
  centered(text, (int)(at * (float)GetScreenHeight()), px(24), LIGHTGRAY);
}
