/**
 * @file codec.h
 * @brief Header for reading and writing little-endian bytes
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

#ifndef CODEC_H
#define CODEC_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/**
 * @brief A buffer that is either being filled or being read
 *
 * The same function describes a record for both directions, so the reader
 * can never disagree with the writer about the order of the fields.
 */
typedef struct {
  uint8_t *data; // Bytes.
  size_t size;   // Bytes that may be used.
  size_t pos;    // Next byte.
  bool writing;  // True stores values, false loads them.
  bool ok;       // False after the first step past the end.
} codec_t;

/**
 * @brief Transfer a 32-bit unsigned number
 *
 * @param c codec
 * @param v number, stored or replaced
 * @return none
 */
void codec_u32(codec_t *c, uint32_t *v);

/**
 * @brief Transfer a 16-bit unsigned number
 *
 * @param c codec
 * @param v number, stored or replaced
 * @return none
 */
void codec_u16(codec_t *c, uint16_t *v);

/**
 * @brief Transfer a signed number
 *
 * @param c codec
 * @param v number, stored or replaced
 * @return none
 */
void codec_int(codec_t *c, int *v);

/**
 * @brief Transfer a float, bit for bit, refusing infinite and undefined ones
 *
 * @param c codec
 * @param v number, stored or replaced
 * @return none
 */
void codec_float(codec_t *c, float *v);

/**
 * @brief Transfer a flag as one byte, 0 or 1
 *
 * @param c codec
 * @param v flag, stored or replaced
 * @return none
 */
void codec_bool(codec_t *c, bool *v);

/**
 * @brief Checksum used by PNG and ZIP
 *
 * @param data bytes
 * @param size number of bytes
 * @return CRC-32
 */
uint32_t codec_crc(const uint8_t *data, size_t size);

#endif // CODEC_H
