/**
 * @file notes.h
 * @brief Header for the release notes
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

#ifndef NOTES_H
#define NOTES_H

#include <stdbool.h>
#include <stdio.h>

// Largest changes file in bytes, and most versions and changes in it.
#define NOTES_BYTES 16384
#define VERSIONS_MAX 32
#define NOTES_MAX 256

/**
 * @brief Kinds of changes, in the order of the notes
 */
typedef enum {
  NOTE_NEW,     // Something that was not there before.
  NOTE_CHANGED, // Something that works in another way.
  NOTE_FIXED,   // A bug that is gone.
  NOTE_KINDS,   // Number of kinds.
} note_kind_t;

/**
 * @brief One change
 */
typedef struct {
  int version;      // Index of its version.
  note_kind_t kind; // Kind.
  const char *text; // Sentence for the player.
} note_t;

/**
 * @brief A changes file in memory
 */
typedef struct {
  char bytes[NOTES_BYTES];            // Text of the file, cut into pieces.
  const char *versions[VERSIONS_MAX]; // Version numbers, newest first.
  int version_count;                  // Versions stored.
  note_t notes[NOTES_MAX];            // Changes in file order.
  int count;                          // Changes stored.
  int bad_line;                       // First line that makes no sense, or 0.
} notes_t;

/**
 * @brief Read a changes file
 *
 * @param n notes
 * @param path file
 * @return false when the file is missing or a line makes no sense
 */
bool notes_load(notes_t *n, const char *path);

/**
 * @brief Write the notes as Markdown, sorted by version and kind
 *
 * @param n notes
 * @param f open file
 * @return none
 */
void notes_print(const notes_t *n, FILE *f);

#endif // NOTES_H
