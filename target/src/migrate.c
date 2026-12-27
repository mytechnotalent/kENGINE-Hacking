/**
 * @file migrate.c
 * @brief Turns old save files into new ones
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

#include "migrate.h"
#include <string.h>

// Bytes before the version, before the first chunk, and before the content
// of a chunk: its name and its size.
#define VERSION_AT 4
#define FIRST_CHUNK 12
#define CHUNK_HEAD 8

int migrate_version(const blob_t *b) {
  if (b->size < FIRST_CHUNK)
    return 0;
  return b->data[VERSION_AT] | b->data[VERSION_AT + 1] << 8;
}

void migrate_stamp(blob_t *b, int version) {
  b->data[VERSION_AT] = (uint8_t)(version & 0xFF);
  b->data[VERSION_AT + 1] = (uint8_t)(version >> 8);
}

bool migrate_chain(blob_t *b, const migrate_fn *steps, int count) {
  int version = migrate_version(b);
  bool ok = version >= 1 && version <= count + 1;
  for (; ok && version <= count; ++version)
    ok = steps[version - 1](b) && migrate_version(b) == version + 1;
  return ok;
}

/**
 * @brief Read a size, lowest byte first
 *
 * @param p four bytes
 * @return number
 */
static size_t get_size(const uint8_t *p) {
  return (size_t)p[0] | (size_t)p[1] << 8 | (size_t)p[2] << 16 |
         (size_t)p[3] << 24;
}

/**
 * @brief Write a size, lowest byte first
 *
 * @param p four bytes
 * @param size number
 * @return none
 */
static void put_size(uint8_t *p, size_t size) {
  for (int i = 0; i < 4; ++i)
    p[i] = (uint8_t)(size >> (8 * i));
}

/**
 * @brief Whether a whole chunk begins at a place
 *
 * @param b file
 * @param at place
 * @return false when its name, its size or its content is cut off
 */
static bool whole_chunk(const blob_t *b, size_t at) {
  return at + CHUNK_HEAD <= b->size &&
         get_size(b->data + at + 4) <= b->size - at - CHUNK_HEAD;
}

/**
 * @brief Find a chunk
 *
 * @param b file
 * @param name four letters
 * @return place of its name, 0 when it is not there or not complete
 */
static size_t find_chunk(const blob_t *b, const char *name) {
  size_t at = FIRST_CHUNK;
  while (whole_chunk(b, at) && memcmp(b->data + at, name, 4) != 0)
    at += CHUNK_HEAD + get_size(b->data + at + 4);
  return whole_chunk(b, at) ? at : 0;
}

/**
 * @brief Add zeros to the end of a chunk
 *
 * @param b file
 * @param at place of the chunk
 * @param more number of zeros
 * @return false when there is no room
 */
static bool grow_chunk(blob_t *b, size_t at, size_t more) {
  size_t size = get_size(b->data + at + 4), end = at + CHUNK_HEAD + size;
  if (more > b->max - b->size)
    return false;
  memmove(b->data + end + more, b->data + end, b->size - end);
  memset(b->data + end, 0, more), b->size += more;
  return put_size(b->data + at + 4, size + more), true;
}

/**
 * @brief Version 1 did not say which map it belongs to
 *
 * Zeros mean that nobody knows.
 *
 * @param b file of version 1
 * @return false when the WRLD chunk is not there
 */
static bool from_1_to_2(blob_t *b) {
  size_t at = find_chunk(b, "WRLD");
  if (at == 0 || !grow_chunk(b, at, MIGRATE_WRLD))
    return false;
  return migrate_stamp(b, 2), true;
}

// One function for each step. A new version adds a line and changes none.
static const migrate_fn STEPS[] = {from_1_to_2};

bool migrate_save(blob_t *b) {
  return migrate_chain(b, STEPS, (int)(sizeof(STEPS) / sizeof(STEPS[0])));
}
