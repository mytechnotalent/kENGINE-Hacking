/**
 * @file paths.h
 * @brief Header for finding the assets and the folder of the player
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

#ifndef PATHS_H
#define PATHS_H

#include <stdbool.h>
#include <stddef.h>

// Longest folder name we accept, with the end of the text.
#define PATHS_MAX 512

/**
 * @brief Systems the game is made for
 */
typedef enum {
  OS_MACOS,   // Apple computers.
  OS_LINUX,   // Linux and similar systems.
  OS_WINDOWS, // Windows.
} os_t;

/**
 * @brief Looks up an environment variable, NULL when it is not set
 */
typedef const char *(*env_fn)(const char *name);

/**
 * @brief Renames a file and returns 0 on success
 */
typedef int (*rename_fn)(const char *from, const char *to);

/**
 * @brief System this program was built for
 *
 * @param none
 * @return system
 */
os_t paths_os(void);

/**
 * @brief Name the program, before any other function of this module is called
 *
 * @param name name of its folder for saves, such as "kENGINE"
 * @param proof a file that is there when the assets are there, NULL when the
 * program has none
 * @return none
 */
void paths_app(const char *name, const char *proof);

/**
 * @brief Work out the folder for saves, options and keys
 *
 * Nothing is created. Any system can be asked for on any other.
 *
 * @param os system
 * @param env looks up environment variables
 * @param out receives the folder without a slash at the end
 * @param size room in out
 * @return false when no variable helps or the name is too long
 */
bool paths_user_folder(os_t os, env_fn env, char *out, size_t size);

/**
 * @brief Go to the assets and remember where the user folder belongs
 *
 * No folder is created yet. A program without assets stays where it is.
 *
 * @param os system
 * @param env looks up environment variables
 * @param program folder of the program, with a slash at the end
 * @return true when the assets were found
 */
bool paths_begin(os_t os, env_fn env, const char *program);

/**
 * @brief The same for the system and the program that are running
 *
 * @param none
 * @return true when the assets were found
 */
bool paths_start(void);

/**
 * @brief Full name of a file in the user folder
 *
 * The folder is created if it does not exist.
 *
 * @param name name such as "slot1.sav"
 * @return path, valid until the next call, empty when there is no folder
 */
const char *paths_user(const char *name);

/**
 * @brief Give a new file the name of an old one, which it replaces
 *
 * @param from new file
 * @param to name of the old file, which may exist or not
 * @return true on success, on failure the old file is still there
 */
bool paths_replace(const char *from, const char *to);

/**
 * @brief The same with another function for renaming, for tests
 *
 * @param move renames one file
 * @param from new file
 * @param to name of the old file
 * @return true on success
 */
bool paths_replace_with(rename_fn move, const char *from, const char *to);

#endif // PATHS_H
