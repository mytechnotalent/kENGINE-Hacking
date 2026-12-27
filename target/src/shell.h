/**
 * @file shell.h
 * @brief Header for the screens around the game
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

#ifndef SHELL_H
#define SHELL_H

#include <stdbool.h>

// Most rows in one menu.
#define ROWS_MAX 10

/**
 * @brief Screens
 */
typedef enum {
  SCR_TITLE,   // First menu.
  SCR_SKILL,   // Choice of difficulty.
  SCR_LOAD,    // Slots to load.
  SCR_SAVE,    // Slots to save.
  SCR_OPTIONS, // Options.
  SCR_KEYS,    // Keys.
  SCR_PAUSE,   // Menu over a stopped game.
  SCR_DEAD,    // The player lost.
  SCR_PACKS,   // Choice of the campaign.
  SCR_INTRO,   // Story.
  SCR_PLAY,    // The game.
  SCR_TALLY,   // Results of a level.
  SCR_ENDING,  // Results of the run.
  SCR_CREDITS, // Who made the game.
  SCR_COUNT,   // Number of screens.
} screen_t;

/**
 * @brief Work the game must do after an input
 */
typedef enum {
  CMD_NONE,   // Nothing.
  CMD_NEW,    // Start a run, the row is the difficulty.
  CMD_LOAD,   // Load the slot of the row.
  CMD_SAVE,   // Save to the slot of the row.
  CMD_RETRY,  // Start the level again.
  CMD_CHANGE, // Change the option of the row by step.
  CMD_BIND,   // Wait for a new key for the row.
  CMD_PACK,   // Choose the campaign of the row, 0 is the main one.
  CMD_DEMO,   // Watch the demo of the last level.
  CMD_QUIT,   // Close the program.
} command_t;

/**
 * @brief Menu keys pressed on one frame
 */
typedef struct {
  int move;   // 1 down, -1 up.
  int step;   // 1 right, -1 left.
  bool enter; // Confirm.
  bool back;  // Go back.
} press_t;

/**
 * @brief One row of a menu
 */
typedef struct {
  const char *text;  // Text, NULL ends the menu.
  screen_t to;       // Screen after Enter.
  command_t command; // Work after Enter.
} row_t;

/**
 * @brief Current screen and row
 */
typedef struct {
  screen_t screen; // Current screen.
  int pick;        // Current row.
  bool playing;    // A game is running behind the menus.
} shell_t;

/**
 * @brief Go to a screen and pick its first row
 *
 * @param s shell
 * @param to screen
 * @return none
 */
void shell_go(shell_t *s, screen_t to);

/**
 * @brief Handle one frame of input on a menu screen
 *
 * @param s shell
 * @param p keys
 * @param row receives the row the command belongs to
 * @return command for the game
 */
command_t shell_input(shell_t *s, press_t p, int *row);

/**
 * @brief Screen that follows a page without a menu
 *
 * @param s intro, results, ending or credits
 * @return SCR_PLAY, SCR_CREDITS or SCR_TITLE
 */
screen_t shell_next(screen_t s);

/**
 * @brief Rows of a screen
 *
 * @param s screen
 * @param count receives the number of rows, 0 for screens without a menu
 * @return first row
 */
const row_t *shell_rows(screen_t s, int *count);

/**
 * @brief Title of a screen
 *
 * @param s screen
 * @return text, empty for screens without a menu
 */
const char *shell_title(screen_t s);

#endif // SHELL_H
