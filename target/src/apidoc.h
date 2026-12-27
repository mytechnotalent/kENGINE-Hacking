/**
 * @file apidoc.h
 * @brief Header for reading the comments of header files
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

#ifndef APIDOC_H
#define APIDOC_H

#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

// Longest name, comment and declaration that can be read.
#define APIDOC_NAME 64
#define APIDOC_TEXT 2048
// Most characters of a complaint.
#define APIDOC_WHY 160

/**
 * @brief Kinds of things a header offers
 */
typedef enum {
  APIDOC_FUNCTION, // Something to call.
  APIDOC_TYPE,     // A type made with typedef.
  APIDOC_MACRO,    // A name made with #define.
} apidoc_kind_t;

/**
 * @brief One thing of a header
 */
typedef struct {
  apidoc_kind_t kind;      // What it is.
  char name[APIDOC_NAME];  // Its name.
  char code[APIDOC_TEXT];  // Its declaration, as it was written.
  char about[APIDOC_TEXT]; // Its comment without stars and slashes.
} apidoc_t;

/**
 * @brief Place in a header where the reading goes on
 */
typedef struct {
  const char *at;          // Next letter.
  char about[APIDOC_TEXT]; // Comment that waits for its declaration.
} apidoc_scan_t;

/**
 * @brief Read the next thing of a header
 *
 * @param s place, set at to the text and about to "" before the first call
 * @param d receives the thing
 * @return false at the end of the text
 */
bool apidoc_next(apidoc_scan_t *s, apidoc_t *d);

/**
 * @brief Compare a comment with its declaration
 *
 * Everything needs a comment. That of a function needs a brief, a line for
 * every parameter in the right order, and a line about the result.
 *
 * @param d thing
 * @param why receives the complaint, APIDOC_WHY characters
 * @return true when nothing is missing
 */
bool apidoc_check(const apidoc_t *d, char *why);

/**
 * @brief Write one thing as Markdown
 *
 * @param d thing
 * @param f open file
 * @return none
 */
void apidoc_write(const apidoc_t *d, FILE *f);

/**
 * @brief Read a whole header and write its chapter of the reference
 *
 * @param name name of the header, for the title and for complaints
 * @param text its text
 * @param f open file for the chapter
 * @param log open file for complaints
 * @param count receives the number of things of each kind, added to what is
 * there
 * @return number of complaints
 */
int apidoc_header(const char *name, const char *text, FILE *f, FILE *log,
                  int *count);

#endif // APIDOC_H
