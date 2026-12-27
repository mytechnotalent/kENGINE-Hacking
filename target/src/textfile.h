/**
 * @file textfile.h
 * @brief Header for bounded file and string helpers
 * @author Kevin Thomas
 * @date 2026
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

#ifndef TEXTFILE_H
#define TEXTFILE_H

#include <stdbool.h>

/**
 * @brief Read a file into a bounded buffer
 *
 * @param path file path
 * @param buf destination, always terminated on success
 * @param cap buffer capacity in bytes
 * @return bytes read, or -1 when cap is not positive or the file will not open
 */
int file_read(const char *path, char *buf, int cap);

/**
 * @brief Write a string to a file
 *
 * @param path file path
 * @param text text to write
 * @return true when every byte reached the file, false on a full disk
 */
bool file_write(const char *path, const char *text);

/**
 * @brief Split text into trimmed lines in place
 *
 * @param text mutable text, modified
 * @param lines receives the line pointers
 * @param max maximum number of lines
 * @return number of lines stored
 */
int text_lines(char *text, char **lines, int max);

/**
 * @brief Trim whitespace from both ends in place
 *
 * @param s mutable string
 * @return none
 */
void text_trim(char *s);

#endif // TEXTFILE_H
