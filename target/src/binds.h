/**
 * @file binds.h
 * @brief Header for keys the player can change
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

#ifndef BINDS_H
#define BINDS_H

#include "sim.h"

/**
 * @brief Things a key can do
 */
typedef enum {
  ACT_FORWARD, // Walk forward.
  ACT_BACK,    // Walk backward.
  ACT_LEFT,    // Step left.
  ACT_RIGHT,   // Step right.
  ACT_TURN_L,  // Turn left.
  ACT_TURN_R,  // Turn right.
  ACT_FIRE,    // Fire.
  ACT_USE,     // Open doors.
  ACT_COUNT,   // Number of actions.
} action_t;

/**
 * @brief One raylib key per action
 */
typedef struct {
  int key[ACT_COUNT]; // Indexed by action_t.
} binds_t;

/**
 * @brief Set the start keys
 *
 * @param b keys
 * @return none
 */
void binds_reset(binds_t *b);

/**
 * @brief Give an action a new key
 *
 * When another action has the key already, the two actions swap keys, so no
 * action is ever without one.
 *
 * @param b keys
 * @param a action
 * @param key raylib key
 * @return none
 */
void binds_set(binds_t *b, action_t a, int key);

/**
 * @brief Name of an action for the screen and the file
 *
 * @param a action
 * @return name
 */
const char *binds_action(action_t a);

/**
 * @brief Name of a key for the screen
 *
 * @param key raylib key
 * @return name such as "W" or "Left Shift"
 */
const char *binds_key(int key);

/**
 * @brief Write the keys as text
 *
 * @param b keys
 * @param path file
 * @return true on success
 */
bool binds_save(const binds_t *b, const char *path);

/**
 * @brief Read keys, refusing a file that leaves an action without its own key
 *
 * @param b keys, untouched on failure
 * @param path file
 * @return true on success
 */
bool binds_load(binds_t *b, const char *path);

/**
 * @brief Turn the keys and the mouse into one command
 *
 * @param b keys
 * @param sensitivity mouse speed, 1 to 20
 * @param dt seconds since the last frame, for turning with keys
 * @return command, with use and weapon only on the frame the key went down
 */
cmd_t binds_read(const binds_t *b, int sensitivity, float dt);

#endif // BINDS_H
