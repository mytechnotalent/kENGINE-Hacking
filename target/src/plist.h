/**
 * @file plist.h
 * @brief Header for the text that describes the program to macOS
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

#ifndef PLIST_H
#define PLIST_H

#include <stdio.h>

/**
 * @brief One entry of the file: a name and a text
 */
typedef struct {
  const char *key;   // Name that macOS knows.
  const char *value; // Text that belongs to it.
} plist_row_t;

/**
 * @brief Entries of the file
 *
 * @param count receives the number of entries
 * @return first entry
 */
const plist_row_t *plist_rows(int *count);

/**
 * @brief Text that belongs to a key
 *
 * @param key name
 * @return text, empty when the key does not exist
 */
const char *plist_value(const char *key);

/**
 * @brief Write the whole Info.plist
 *
 * @param out open file
 * @return none
 */
void plist_print(FILE *out);

#endif // PLIST_H
