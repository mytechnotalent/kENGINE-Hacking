/**
 * @file demo.h
 * @brief Header for recorded levels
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

#ifndef DEMO_H
#define DEMO_H

#include "codec.h"
#include "flow.h"

// Version of the file format.
#define DEMO_FORMAT 1
// Longest names in a demo, with their ends.
#define DEMO_NAME 24
// Most steps, half an hour, and most bytes of commands.
#define DEMO_STEPS (30 * 60 * 60)
#define DEMO_BYTES (1024 * 1024)

/**
 * @brief Whether a demo can be shown
 */
typedef enum {
  DEMO_OK,      // It can.
  DEMO_MISSING, // There is no file.
  DEMO_DAMAGED, // The file is not complete, or was changed.
  DEMO_OLD,     // The file has another format.
  DEMO_GAME,    // It was recorded with another version of the game.
  DEMO_LEVEL,   // The level is not installed.
  DEMO_MAP,     // The map is not the same.
} demo_state_t;

/**
 * @brief What a level began with, and how it ended
 */
typedef struct {
  char game[DEMO_NAME];     // Version of the game, such as "1.1.0".
  char campaign[DEMO_NAME]; // Short name of the campaign, "" for the main one.
  uint32_t map;             // Checksum of the map file.
  int level;                // Level in the campaign, from 0.
  int skill;                // Difficulty.
  bool carrying;            // Whether the player brought something along.
  player_t carry;           // What sim_carry hands over.
  int steps;                // Number of commands.
  uint32_t end;             // Checksum of the simulation after the last one.
} demo_head_t;

/**
 * @brief A recorded level
 */
typedef struct {
  demo_head_t head;         // Beginning and end.
  uint8_t data[DEMO_BYTES]; // The commands.
  size_t size;              // Bytes of data in use.
  size_t pos;               // Next byte.
  int step;                 // Next step.
  cmd_t last;               // Command of the step before.
} demo_t;

/**
 * @brief Begin to record a level
 *
 * @param d demo, more than a megabyte, so never a local variable
 * @param f run at the beginning of the level
 * @return none
 */
void demo_start(demo_t *d, const flow_t *f);

/**
 * @brief Record the command of one step
 *
 * @param d demo
 * @param c command that sim_tick receives
 * @return false when the demo is full
 */
bool demo_add(demo_t *d, const cmd_t *c);

/**
 * @brief Write a demo
 *
 * @param d demo
 * @param s simulation after the last step
 * @param path file
 * @return true on success
 */
bool demo_save(demo_t *d, const sim_t *s, const char *path);

/**
 * @brief Read a demo and check every command in it
 *
 * @param d demo, not to be used unless the result is DEMO_OK
 * @param path file
 * @return DEMO_OK, or why it cannot be used
 */
demo_state_t demo_load(demo_t *d, const char *path);

/**
 * @brief Choose the campaign of a demo and load its level
 *
 * @param d demo, set to its first step
 * @param f run, replaced
 * @param s simulation, replaced
 * @return DEMO_OK, or why it cannot be shown; then the campaign stays the same
 */
demo_state_t demo_enter(demo_t *d, flow_t *f, sim_t *s);

/**
 * @brief Command of the next step
 *
 * @param d demo
 * @param c receives the command
 * @return false at the end
 */
bool demo_next(demo_t *d, cmd_t *c);

/**
 * @brief Go back to the first step
 *
 * @param d demo
 * @return none
 */
void demo_rewind(demo_t *d);

/**
 * @brief Whether the simulation ended as it did when the demo was recorded
 *
 * @param d demo after its last step
 * @param s simulation
 * @return true when both are the same to the last bit
 */
bool demo_same(const demo_t *d, const sim_t *s);

/**
 * @brief Text for the player
 *
 * @param s state
 * @return sentence
 */
const char *demo_text(demo_state_t s);

#endif // DEMO_H
