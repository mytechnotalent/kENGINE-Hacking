/**
 * @file settings.h
 * @brief Header for the options of the game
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

#ifndef SETTINGS_H
#define SETTINGS_H

#include <stdbool.h>

/**
 * @brief Rows of the options screen
 */
typedef enum {
  OPT_VOLUME,      // Sound volume, 0 to 10.
  OPT_SENSITIVITY, // Mouse speed, 1 to 20.
  OPT_VIEW,        // Field of view in steps of 5 degrees, 10 to 20.
  OPT_FULLSCREEN,  // 0 or 1.
  OPT_COUNT,       // Number of options.
} option_t;

/**
 * @brief All options as whole numbers
 */
typedef struct {
  int value[OPT_COUNT]; // Indexed by option_t.
} settings_t;

/**
 * @brief Name, limits and start value of one option
 */
typedef struct {
  const char *name; // Name in the file and on the screen.
  int min, max;     // Limits.
  int start;        // Start value.
} option_def_t;

/**
 * @brief Table of options, indexed by option_t
 */
extern const option_def_t OPTIONS[OPT_COUNT];

/**
 * @brief Set every option to its start value
 *
 * @param s settings
 * @return none
 */
void settings_reset(settings_t *s);

/**
 * @brief Change one option by a number of steps, stopping at its limits
 *
 * @param s settings
 * @param o option
 * @param steps steps, negative to lower
 * @return none
 */
void settings_change(settings_t *s, option_t o, int steps);

/**
 * @brief Write the settings as text, one "name value" per line
 *
 * @param s settings
 * @param path file
 * @return true on success
 */
bool settings_save(const settings_t *s, const char *path);

/**
 * @brief Read settings, ignoring unknown names and limiting every value
 *
 * @param s settings, options missing in the file keep their value
 * @param path file
 * @return false when the file cannot be opened
 */
bool settings_load(settings_t *s, const char *path);

#endif // SETTINGS_H
