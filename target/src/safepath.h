/**
 * @file safepath.h
 * @brief Header for names that stay inside a folder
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

#ifndef SAFEPATH_H
#define SAFEPATH_H

#include <stdbool.h>
#include <stddef.h>

// Longest name inside a folder, and longest full name, with the end.
#define SAFE_NAME 96
#define SAFE_PATH 1024

/**
 * @brief What a name inside a folder leads to
 */
typedef enum {
  SAFE_OK,      // A normal file or folder that belongs to the root.
  SAFE_MISSING, // Nothing there.
  SAFE_BAD,     // The name itself is not allowed.
  SAFE_LINK,    // A link, which may lead anywhere.
  SAFE_KIND,    // A folder instead of a file, or the other way round.
} safe_t;

/**
 * @brief Whether a name can only mean something inside a folder
 *
 * Allowed are letters, digits, '_', '-', '.' and '/'. No part between two
 * slashes may be empty or begin with a dot. That excludes "/etc/passwd",
 * "../save", "C:\\file" and hidden files.
 *
 * @param name name such as "maps/level1.json"
 * @return true when the name is harmless on every system
 */
bool safepath_name(const char *name);

/**
 * @brief Find a file inside a folder without ever leaving it
 *
 * Every folder on the way is looked at. A link anywhere is refused.
 *
 * @param root folder that must not be left
 * @param name name inside of it
 * @param out receives the full name, SAFE_PATH bytes, empty unless SAFE_OK
 * @return SAFE_OK for a file that may be read
 */
safe_t safepath_file(const char *root, const char *name, char *out);

/**
 * @brief The same for a folder
 *
 * @param root folder that must not be left
 * @param name name inside of it
 * @param out receives the full name, SAFE_PATH bytes, empty unless SAFE_OK
 * @return SAFE_OK for a real folder
 */
safe_t safepath_folder(const char *root, const char *name, char *out);

/**
 * @brief Words for a result
 *
 * @param s result
 * @return text such as "is a link"
 */
const char *safepath_text(safe_t s);

#endif // SAFEPATH_H
