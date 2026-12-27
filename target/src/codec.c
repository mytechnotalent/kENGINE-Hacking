/**
 * @file codec.c
 * @brief Reading and writing little-endian bytes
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

#include "codec.h"
#include <math.h>
#include <string.h>

/**
 * @brief Store or load the byte at the current position
 *
 * @param c codec with space left
 * @param out byte to store when writing
 * @return byte in the buffer afterwards
 */
static uint32_t one_byte(codec_t *c, uint8_t out) {
  if (c->writing)
    c->data[c->pos] = out;
  return c->data[c->pos];
}

/**
 * @brief Transfer a number of 1 to 4 bytes, lowest byte first
 *
 * @param c codec
 * @param v number, stored or replaced
 * @param bytes size in the file
 * @return none
 */
static void transfer(codec_t *c, uint32_t *v, size_t bytes) {
  uint32_t in = 0;
  c->ok = c->ok && bytes <= c->size - c->pos;
  for (size_t i = 0; c->ok && i < bytes; ++i, ++c->pos)
    in |= one_byte(c, (uint8_t)(*v >> (8 * i))) << (8 * i);
  *v = c->writing ? *v : in;
}

void codec_u32(codec_t *c, uint32_t *v) { transfer(c, v, 4); }

void codec_u16(codec_t *c, uint16_t *v) {
  uint32_t wide = *v;
  transfer(c, &wide, 2);
  *v = (uint16_t)wide;
}

void codec_int(codec_t *c, int *v) {
  uint32_t bits;
  memcpy(&bits, v, sizeof(bits));
  transfer(c, &bits, 4);
  memcpy(v, &bits, sizeof(bits));
}

void codec_float(codec_t *c, float *v) {
  uint32_t bits;
  memcpy(&bits, v, sizeof(bits));
  transfer(c, &bits, 4);
  memcpy(v, &bits, sizeof(bits));
  c->ok = c->ok && isfinite(*v);
}

void codec_bool(codec_t *c, bool *v) {
  uint32_t byte = *v;
  transfer(c, &byte, 1);
  *v = byte == 1;
  c->ok = c->ok && byte <= 1;
}

uint32_t codec_crc(const uint8_t *data, size_t size) {
  uint32_t crc = 0xFFFFFFFFu;
  for (size_t i = 0; i < size * 8; ++i) {
    crc ^= i % 8 == 0 ? data[i / 8] : 0u;
    crc = (crc >> 1) ^ (0xEDB88320u & (0u - (crc & 1u)));
  }
  return ~crc;
}
