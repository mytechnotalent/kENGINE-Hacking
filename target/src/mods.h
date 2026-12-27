/**
 * @file mods.h
 * @brief Header for files that replace files of the game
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

#ifndef MODS_H
#define MODS_H

#include <stdio.h>

// Folder of the mods inside the user folder.
#define MODS_FOLDER "mods"
// Most mods, and longest name with its end.
#define MODS_MAX 16
#define MODS_NAME 32

/**
 * @brief Find the mods in a folder
 *
 * Every folder in it is one mod. They are used in the order of the alphabet,
 * and the first one that has a file wins. Nothing is ever written.
 *
 * @param folder folder with the mods, need not exist
 * @param log receives a line for everything that is refused, may be NULL
 * @return number of mods
 */
int mods_open(const char *folder, FILE *log);

/**
 * @brief Forget all mods, so that the game uses its own files
 *
 * @param none
 * @return none
 */
void mods_close(void);

/**
 * @brief Number of mods in use
 *
 * @param none
 * @return count
 */
int mods_count(void);

/**
 * @brief Name of a mod
 *
 * @param i number, 0 to mods_count() - 1
 * @return name of its folder
 */
const char *mods_name(int i);

/**
 * @brief File to load instead of a file of the game
 *
 * A file that leaves the folder of the mod, or does not fit, is refused and
 * named in the log. The next mod or the game itself takes its place.
 *
 * @param asset file of the game such as "assets/tiles.png"
 * @return the file to load, valid until the next call
 */
const char *mods_file(const char *asset);

/**
 * @brief Print every mod and every file of the game it replaces
 *
 * @param out receives the lines
 * @return number of replaced files
 */
int mods_report(FILE *out);

#endif // MODS_H
