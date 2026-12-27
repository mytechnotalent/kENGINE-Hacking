/**
 * @file demofile.c
 * @brief Reads and writes demo files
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

#include "demo.h"
#include "paths.h"
#include "raylib.h"
#include "sane.h"
#include "savegame.h"
#include <stdio.h>
#include <string.h>

// First four bytes of a file, the letters K, D, E and M.
#define MAGIC 0x4D45444Bu
// Room for everything that is not a command, more than there really is.
#define EXTRA 1024

// A file while it is written or read.
static uint8_t file[DEMO_BYTES + EXTRA];

/**
 * @brief Transfer a short text
 *
 * @param c codec
 * @param text text with room for DEMO_NAME letters
 * @return none
 */
static void io_text(codec_t *c, char *text) {
  for (int i = 0; i < DEMO_NAME; ++i) {
    uint16_t letter = (unsigned char)text[i];
    codec_u16(c, &letter), text[i] = (char)letter;
  }
  c->ok = c->ok && text[DEMO_NAME - 1] == '\0';
}

/**
 * @brief Transfer what the player brought along
 *
 * @param c codec
 * @param p player
 * @return none
 */
static void io_carry(codec_t *c, player_t *p) {
  codec_float(c, &p->health.hp), codec_float(c, &p->health.armor);
  codec_float(c, &p->health.absorb), codec_int(c, &p->weapon);
  for (int i = 0; i < AMMO_COUNT; ++i)
    codec_int(c, &p->ammo[i]);
  for (int i = 0; i < WEAPON_COUNT; ++i)
    codec_bool(c, &p->owned[i]);
}

/**
 * @brief Transfer everything but the commands
 *
 * @param c codec
 * @param h beginning and end of a level
 * @return none
 */
static void io_head(codec_t *c, demo_head_t *h) {
  io_text(c, h->game), io_text(c, h->campaign);
  codec_u32(c, &h->map), codec_int(c, &h->level), codec_int(c, &h->skill);
  codec_bool(c, &h->carrying), io_carry(c, &h->carry);
  codec_int(c, &h->steps), codec_u32(c, &h->end);
}

/**
 * @brief Transfer the first six bytes
 *
 * @param c codec
 * @return DEMO_OLD for a demo in a format that this program does not know
 */
static demo_state_t io_magic(codec_t *c) {
  uint32_t magic = MAGIC;
  uint16_t format = DEMO_FORMAT;
  codec_u32(c, &magic), codec_u16(c, &format);
  if (!c->ok || magic != MAGIC)
    return DEMO_DAMAGED;
  return format == DEMO_FORMAT ? DEMO_OK : DEMO_OLD;
}

/**
 * @brief Transfer the commands, which are bytes already
 *
 * @param c codec
 * @param d demo
 * @return none
 */
static void io_data(codec_t *c, demo_t *d) {
  uint32_t size = (uint32_t)d->size;
  codec_u32(c, &size), c->ok = c->ok && size <= DEMO_BYTES;
  d->size = c->ok && size <= c->size - c->pos ? size : 0;
  uint8_t *here = file + c->pos;
  memcpy(c->writing ? here : d->data, c->writing ? d->data : here, d->size);
  c->ok = c->ok && d->size == size, c->pos += d->size;
}

/**
 * @brief Transfer a whole file without its checksum
 *
 * @param d demo
 * @param c codec
 * @return DEMO_OK, or why the file cannot be used
 */
static demo_state_t io_file(demo_t *d, codec_t *c) {
  demo_state_t state = io_magic(c);
  if (state != DEMO_OK)
    return state;
  io_head(c, &d->head), io_data(c, d);
  return c->ok && (c->writing || c->pos == c->size) ? DEMO_OK : DEMO_DAMAGED;
}

/**
 * @brief Write the buffer to a new file and put it in place of the old one
 *
 * @param path file
 * @param size bytes to write
 * @return true on success
 */
static bool store(const char *path, size_t size) {
  const char *temp = TextFormat("%s.tmp", path);
  return path[0] != '\0' && SaveFileData(temp, file, (int)size) &&
         paths_replace(temp, path);
}

bool demo_save(demo_t *d, const sim_t *s, const char *path) {
  codec_t c = {file, sizeof(file), 0, true, true};
  d->head.end = save_sum(s);
  bool ok = io_file(d, &c) == DEMO_OK;
  uint32_t sum = codec_crc(file, c.pos);
  codec_u32(&c, &sum);
  return ok && c.ok && store(path, c.pos);
}

/**
 * @brief Read a file into the buffer
 *
 * @param path file
 * @param n receives its size, 0 when it is too small or too large
 * @return false when there is no file
 */
static bool slurp(const char *path, size_t *n) {
  FILE *f = fopen(path, "rb");
  if (f == NULL)
    return false;
  *n = fread(file, 1, sizeof(file), f);
  *n = fclose(f) == 0 && *n > 4 && *n < sizeof(file) ? *n : 0;
  return true;
}

/**
 * @brief Compare the last four bytes with the checksum of all others
 *
 * @param n size of the file
 * @return true when they are the same
 */
static bool intact(size_t n) {
  uint32_t sum = 0;
  codec_t end = {file, n, n - 4, false, n > 4};
  codec_u32(&end, &sum);
  return end.ok && sum == codec_crc(file, n - 4);
}

/**
 * @brief Whether the beginning of a demo makes sense
 *
 * @param h beginning and end of a level
 * @return true when it does
 */
static bool sane_head(const demo_head_t *h) {
  return h->steps >= 0 && h->steps <= DEMO_STEPS && h->skill >= 0 &&
         h->skill <= 2 && (!h->carrying || sane_player(&h->carry));
}

/**
 * @brief Whether every command of a demo makes sense
 *
 * A checksum only tells that a file is as it was written. Anybody can write a
 * file with a good checksum, so every number is looked at once.
 *
 * @param d demo
 * @return true when there are as many commands as there should be
 */
static bool sane_commands(demo_t *d) {
  bool ok = true;
  demo_rewind(d);
  for (cmd_t c; ok && d->step < d->head.steps;)
    ok = demo_next(d, &c) && sane_command(&c);
  return ok && d->pos == d->size;
}

/**
 * @brief Read the buffer and look at every number
 *
 * @param d demo
 * @param n bytes before the checksum
 * @return DEMO_OK, or why it cannot be used
 */
static demo_state_t decode(demo_t *d, size_t n) {
  codec_t c = {file, n, 0, false, true};
  demo_state_t state = io_file(d, &c);
  if (state != DEMO_OK)
    return state;
  return sane_head(&d->head) && sane_commands(d) ? DEMO_OK : DEMO_DAMAGED;
}

demo_state_t demo_load(demo_t *d, const char *path) {
  size_t n = 0;
  if (!slurp(path, &n))
    return DEMO_MISSING;
  return intact(n) ? decode(d, n - 4) : DEMO_DAMAGED;
}
