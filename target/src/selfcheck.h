/**
 * @file selfcheck.h
 * @brief Header for a check of the program without a window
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

#ifndef SELFCHECK_H
#define SELFCHECK_H

#include "campaign.h"
#include <stdbool.h>

/**
 * @brief How many files of each kind there should be, or were found
 */
typedef struct {
  int pictures; // PNG files.
  int sounds;   // OGG files.
  int levels;   // Maps of the campaign.
} files_t;

/**
 * @brief Number of files the game needs
 *
 * @param none
 * @return counts
 */
files_t selfcheck_needed(void);

/**
 * @brief Load every file the game needs and count what worked
 *
 * @param none
 * @return counts
 */
files_t selfcheck_found(void);

/**
 * @brief Write a file into the user folder twice, read it and remove it
 *
 * The file is called check.sav, so no save of the player is touched.
 *
 * @param none
 * @return true when all of it works
 */
bool selfcheck_saves(void);

/**
 * @brief Let the bot play a campaign from the first level on
 *
 * @param c campaign, NULL for the main one, which is chosen again at the end
 * @return number of levels it finished before one failed
 */
int selfcheck_play(const campaign_t *c);

/**
 * @brief Check the program and print the result
 *
 * @param none
 * @return 0 when everything works, 1 otherwise
 */
int selfcheck_run(void);

#endif // SELFCHECK_H
