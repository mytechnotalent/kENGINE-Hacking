/**
 * @file migrate.h
 * @brief Header for old save files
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

#ifndef MIGRATE_H
#define MIGRATE_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

// Bytes that version 2 adds to the WRLD chunk: a checksum and a name.
#define MIGRATE_WRLD 28

/**
 * @brief A file in memory, without its checksum
 */
typedef struct {
  uint8_t *data; // Bytes.
  size_t size;   // Bytes in use.
  size_t max;    // Bytes that may be used.
} blob_t;

/**
 * @brief Turn a file of one version into the next one
 *
 * It returns false when the file is not what it should be.
 */
typedef bool (*migrate_fn)(blob_t *b);

/**
 * @brief Version of a file
 *
 * @param b file
 * @return version, 0 when the file is too short to have one
 */
int migrate_version(const blob_t *b);

/**
 * @brief Write another version into a file
 *
 * @param b file with a version
 * @param version version
 * @return none
 */
void migrate_stamp(blob_t *b, int version);

/**
 * @brief Convert a file step by step
 *
 * steps[0] turns version 1 into 2, steps[1] turns 2 into 3, and so on. A file
 * that is new already stays as it is.
 *
 * @param b file
 * @param steps one function for each step
 * @param count number of steps, so the newest version is count + 1
 * @return false for versions that are unknown, and when a step fails
 */
bool migrate_chain(blob_t *b, const migrate_fn *steps, int count);

/**
 * @brief Convert a save file to the newest version
 *
 * @param b file
 * @return true on success
 */
bool migrate_save(blob_t *b);

#endif // MIGRATE_H
