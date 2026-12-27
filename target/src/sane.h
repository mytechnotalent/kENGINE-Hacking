/**
 * @file sane.h
 * @brief Header for doubts about numbers from a file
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

#ifndef SANE_H
#define SANE_H

#include "sim.h"

/**
 * @brief Whether a player can exist
 *
 * @param p player from a file
 * @return false for numbers that would index outside a table, and for a
 * weapon in hand that the player does not own
 */
bool sane_player(const player_t *p);

/**
 * @brief Whether a command can come from keys and a mouse
 *
 * @param c command from a file
 * @return false when it walks faster than a key can, or turns absurdly far
 */
bool sane_command(const cmd_t *c);

/**
 * @brief Look for something in a level that cannot happen in the game
 *
 * @param s simulation from a file, with its map loaded
 * @return text that names the first broken rule, NULL when all is well
 */
const char *sane_level(const sim_t *s);

#endif // SANE_H
