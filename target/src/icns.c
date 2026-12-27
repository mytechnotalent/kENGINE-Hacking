/**
 * @file icns.c
 * @brief Reads the list of pictures in an icon file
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

#include "icns.h"
#include <string.h>

// Bytes in front of the file, and in front of every entry.
#define HEAD 8

/**
 * @brief A type and the size it stands for
 */
typedef struct {
  const char *type; // Four letters.
  int pixels;       // Width and height.
} size_row_t;

// Types that iconutil writes. Two types can have the same number of pixels.
static const size_row_t SIZES[] = {
    {"ic04", 16},  {"ic05", 32},  {"ic11", 32},  {"ic12", 64},  {"ic07", 128},
    {"ic08", 256}, {"ic13", 256}, {"ic09", 512}, {"ic14", 512}, {"ic10", 1024}};

int icns_pixels(const char *type) {
  for (size_t i = 0; i < sizeof(SIZES) / sizeof(SIZES[0]); ++i)
    if (strcmp(SIZES[i].type, type) == 0)
      return SIZES[i].pixels;
  return 0;
}

/**
 * @brief Read a number of four bytes, the biggest part first
 *
 * @param b first byte
 * @return number
 */
static size_t number(const unsigned char *b) {
  return (size_t)b[0] << 24 | (size_t)b[1] << 16 | (size_t)b[2] << 8 | b[3];
}

/**
 * @brief Read one entry
 *
 * @param b first byte of the entry
 * @param left bytes from there to the end of the file
 * @param e receives the entry
 * @return false when the entry does not fit into the file
 */
static bool entry(const unsigned char *b, size_t left, icon_t *e) {
  if (left < HEAD)
    return false;
  memcpy(e->type, b, 4), e->type[4] = '\0';
  e->pixels = icns_pixels(e->type), e->bytes = number(b + 4);
  return e->bytes >= HEAD && e->bytes <= left;
}

/**
 * @brief Put a picture at the end of the list, if it is one and fits
 *
 * @param out list
 * @param count pictures in the list
 * @param max room in the list
 * @param e entry
 * @return new number of pictures
 */
static int keep(icon_t *out, int count, int max, const icon_t *e) {
  if (e->pixels == 0 || count >= max)
    return count;
  out[count] = *e;
  return count + 1;
}

int icns_read(const unsigned char *b, size_t n, icon_t *out, int max) {
  bool ok = n >= HEAD && memcmp(b, "icns", 4) == 0 && number(b + 4) == n;
  int count = ok ? 0 : -1;
  icon_t e = {"", 0, HEAD};
  for (size_t at = HEAD; count >= 0 && at < n; at += e.bytes)
    count = entry(b + at, n - at, &e) ? keep(out, count, max, &e) : -1;
  return count;
}

bool icns_complete(const icon_t *icons, int count) {
  int seen = 0;
  for (int i = 0; i < count; ++i)
    seen |= icons[i].pixels;
  return seen == (16 | 32 | 64 | 128 | 256 | 512 | 1024);
}
