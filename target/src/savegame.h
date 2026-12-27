/**
 * @file savegame.h
 * @brief Header for save slots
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

#ifndef SAVEGAME_H
#define SAVEGAME_H

#include "flow.h"

// Version of the file format. migrate.c turns every older one into this one.
#define SAVE_VERSION 2
// Longest name of a campaign in a file, with its end.
#define SAVE_ID 24
// Number of slots.
#define SAVE_SLOTS 3
// Largest file in bytes.
#define SAVE_MAX 65536

/**
 * @brief Write the whole game, keeping the old file if anything fails
 *
 * @param path file
 * @param f run
 * @param s simulation
 * @return true on success
 */
bool save_write(const char *path, const flow_t *f, const sim_t *s);

/**
 * @brief Read a game
 *
 * The level comes from its map file. Everything that moves comes from the
 * save. A missing, damaged or impossible file changes nothing. A file of an
 * older version is converted, and the old one is kept beside it: slot1.sav
 * becomes slot1.sav.v1.
 *
 * @param path file
 * @param f run, untouched on failure
 * @param s simulation, untouched on failure
 * @return true on success
 */
bool save_read(const char *path, flow_t *f, sim_t *s);

/**
 * @brief Why save_read has refused the last file
 *
 * @param none
 * @return text for the player, "" when it was loaded
 */
const char *save_problem(void);

/**
 * @brief Checksum of everything about a level that a save would hold
 *
 * @param s simulation
 * @return equal numbers for simulations that go on in the same way
 */
uint32_t save_sum(const sim_t *s);

/**
 * @brief File name of a slot of the campaign that is being played
 *
 * Every map pack has files of its own, such as "annex-slot1.sav".
 *
 * @param slot 0 to SAVE_SLOTS - 1
 * @return path, valid until the next call
 */
const char *save_path(int slot);

#endif // SAVEGAME_H
