/**
 * @file binds.c
 * @brief Keys the player can change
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

#include "binds.h"
#include "raymath.h"
#include <stdio.h>
#include <string.h>

// Radians per mouse pixel for each step of sensitivity.
#define MOUSE_STEP 0.0003f
// Turning speed with keys, in radians per second.
#define KEY_TURN 2.7f

// File and screen names, in the order of action_t.
static const char *const ACTIONS[ACT_COUNT] = {
    "forward", "back", "left", "right", "turnleft", "turnright", "fire", "use"};
// Start keys.
static const int START[ACT_COUNT] = {
    KEY_W, KEY_S, KEY_A, KEY_D, KEY_LEFT, KEY_RIGHT, KEY_LEFT_CONTROL, KEY_E};

/**
 * @brief A key without a letter and its name
 */
typedef struct {
  int key;          // raylib key.
  const char *name; // Name.
} key_name_t;

// Names of the keys that print nothing.
static const key_name_t NAMES[] = {{KEY_SPACE, "Space"},
                                   {KEY_ENTER, "Enter"},
                                   {KEY_TAB, "Tab"},
                                   {KEY_LEFT, "Left"},
                                   {KEY_RIGHT, "Right"},
                                   {KEY_UP, "Up"},
                                   {KEY_DOWN, "Down"},
                                   {KEY_LEFT_SHIFT, "Left Shift"},
                                   {KEY_RIGHT_SHIFT, "Right Shift"},
                                   {KEY_LEFT_CONTROL, "Left Ctrl"},
                                   {KEY_RIGHT_CONTROL, "Right Ctrl"},
                                   {KEY_LEFT_ALT, "Left Alt"},
                                   {KEY_RIGHT_ALT, "Right Alt"}};

void binds_reset(binds_t *b) { memcpy(b->key, START, sizeof(START)); }

void binds_set(binds_t *b, action_t a, int key) {
  for (int i = 0; i < ACT_COUNT; ++i)
    if (b->key[i] == key)
      b->key[i] = b->key[a];
  b->key[a] = key;
}

const char *binds_action(action_t a) { return ACTIONS[a]; }

const char *binds_key(int key) {
  static char letter[2];
  for (size_t i = 0; i < sizeof(NAMES) / sizeof(NAMES[0]); ++i)
    if (NAMES[i].key == key)
      return NAMES[i].name;
  letter[0] = key > KEY_SPACE && key < 127 ? (char)key : '?';
  return letter;
}

bool binds_save(const binds_t *b, const char *path) {
  FILE *f = fopen(path, "w");
  for (int i = 0; f != NULL && i < ACT_COUNT; ++i)
    fprintf(f, "%s %d\n", ACTIONS[i], b->key[i]);
  bool ok = f != NULL && ferror(f) == 0;
  return f != NULL && fclose(f) == 0 && ok;
}

/**
 * @brief Whether every action has a key of its own
 *
 * @param b keys
 * @return false for missing or repeated keys
 */
static bool complete(const binds_t *b) {
  for (int i = 0; i < ACT_COUNT; ++i)
    for (int j = 0; j <= i; ++j)
      if (b->key[i] <= 0 || (j < i && b->key[i] == b->key[j]))
        return false;
  return true;
}

/**
 * @brief Read the lines of a file into the keys
 *
 * @param b keys
 * @param f open file
 * @return none
 */
static void read_lines(binds_t *b, FILE *f) {
  char name[16];
  int key;
  while (fscanf(f, "%15s %6d", name, &key) == 2)
    for (int i = 0; i < ACT_COUNT; ++i)
      if (strcmp(name, ACTIONS[i]) == 0)
        b->key[i] = key;
}

bool binds_load(binds_t *b, const char *path) {
  binds_t fresh = {{0}};
  FILE *f = fopen(path, "r");
  if (f == NULL)
    return false;
  read_lines(&fresh, f), fclose(f);
  return complete(&fresh) && (*b = fresh, true);
}

/**
 * @brief Difference of two keys as a number
 *
 * @param b keys
 * @param plus action that counts as 1
 * @param minus action that counts as -1
 * @return -1, 0 or 1
 */
static float axis(const binds_t *b, action_t plus, action_t minus) {
  return (float)(IsKeyDown(b->key[plus]) - IsKeyDown(b->key[minus]));
}

/**
 * @brief Number key pressed on this frame
 *
 * @param none
 * @return weapon number from 1, 0 for none
 */
static int weapon_key(void) {
  for (int i = 0; i < WEAPON_COUNT; ++i)
    if (IsKeyPressed(KEY_ONE + i))
      return i + 1;
  return 0;
}

cmd_t binds_read(const binds_t *b, int sensitivity, float dt) {
  Vector2 m = Vector2Scale(GetMouseDelta(), (float)sensitivity * MOUSE_STEP);
  cmd_t c = {.weapon = weapon_key(), .use = IsKeyPressed(b->key[ACT_USE])};
  c.forward = axis(b, ACT_FORWARD, ACT_BACK);
  c.strafe = axis(b, ACT_RIGHT, ACT_LEFT);
  c.turn = axis(b, ACT_TURN_R, ACT_TURN_L) * KEY_TURN * dt + m.x, c.tilt = -m.y;
  return c.fire = IsKeyDown(b->key[ACT_FIRE]) || IsMouseButtonDown(0), c;
}
