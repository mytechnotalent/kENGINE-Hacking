/**
 * @file run.c
 * @brief A run through many caves and its best score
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

#include "run.h"
#include "dig.h"

// First four bytes of the file, the letters L, A, N and T.
#define MAGIC 0x544E414Cu
// Bytes of the file: the letters, the score and a checksum.
#define BYTES 12
// More points than anybody can get; more must be damage.
#define SCORE_MAX 1000000

void run_start(run_t *r, unsigned seed) {
  r->seed = seed, r->depth = 1, r->score = 0;
  dig_cave(&r->cave, seed, 1);
}

bool run_turn(run_t *r, int dx, int dy) {
  int before = cave_left(&r->cave);
  bool played = cave_step(&r->cave, dx, dy);
  r->score += (before - cave_left(&r->cave)) * RUN_LAMP;
  r->score += played && r->cave.end == CAVE_WON ? r->cave.oil : 0;
  r->best = r->score > r->best ? r->score : r->best;
  return played;
}

void run_next(run_t *r, unsigned seed) {
  if (r->cave.end == CAVE_WON)
    dig_cave(&r->cave, r->seed, ++r->depth);
  else if (r->cave.end != CAVE_PLAYING)
    run_start(r, seed);
}

/**
 * @brief Write or read the three numbers of the file
 *
 * @param data 12 bytes
 * @param best score
 * @param writing true writes, false reads
 * @return true when the numbers make sense
 */
static bool pass(uint8_t *data, int *best, bool writing) {
  codec_t c = {data, BYTES, 0, writing, true};
  uint32_t magic = MAGIC, crc;
  codec_u32(&c, &magic), codec_int(&c, best);
  uint32_t sum = crc = codec_crc(data, c.pos);
  codec_u32(&c, &crc);
  return c.ok && magic == MAGIC && crc == sum;
}

bool run_save(const run_t *r, const char *path) {
  uint8_t data[BYTES];
  int best = r->best;
  return path[0] != '\0' && pass(data, &best, true) &&
         SaveFileData(path, data, BYTES);
}

bool run_load(run_t *r, const char *path) {
  int size = 0, best = 0;
  uint8_t *data = FileExists(path) ? LoadFileData(path, &size) : NULL;
  bool ok = data != NULL && size == BYTES && pass(data, &best, false);
  ok = ok && best >= 0 && best <= SCORE_MAX;
  r->best = ok ? best : 0;
  return UnloadFileData(data), ok;
}
