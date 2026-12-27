/**
 * @file bot.h
 * @brief Header for a bot that plays with the same commands as a person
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

#ifndef BOT_H
#define BOT_H

#include "sim.h"

/**
 * @brief What the bot remembers between steps
 */
typedef struct {
  int dist[MAP_MAX]; // Steps from the player to every cell, -1 unreachable.
  int from[MAP_MAX]; // Cell before each cell on the way.
  int target;        // Cell the bot walks to, -1 for none.
  bool ready;        // True after the first search.
} bot_t;

/**
 * @brief Decide the next command
 *
 * The bot reads the simulation and never changes it. It takes useful items,
 * fights what it sees, and leaves when nothing else can be reached.
 *
 * @param b bot, all zero at the start of a level
 * @param s simulation
 * @return command for one step
 */
cmd_t bot_think(bot_t *b, const sim_t *s);

#endif // BOT_H
