/**
 * @file manifest.c
 * @brief The list of all files the game needs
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

#include "manifest.h"
#include "codec.h"
#include <inttypes.h>
#include <string.h>

// Largest file in bytes.
#define FILE_LIMIT (1024 * 1024)
// Room for a folder and a path.
#define FULL_PATH 512
// Room for one line of the list.
#define LINE 160

// Bytes of the file that is being measured.
static uint8_t bytes[FILE_LIMIT];

/**
 * @brief Read a file of the game
 *
 * @param root folder of the game
 * @param path path from there
 * @return number of bytes, -1 when it cannot be read, FILE_LIMIT when it is
 * too large
 */
static long slurp(const char *root, const char *path) {
  char full[FULL_PATH];
  snprintf(full, sizeof(full), "%s/%s", root, path);
  FILE *f = fopen(full, "rb");
  long n = f != NULL ? (long)fread(bytes, 1, sizeof(bytes), f) : -1;
  return f != NULL && fclose(f) == 0 ? n : -1;
}

/**
 * @brief Whether the list has room for a path
 *
 * @param m list
 * @param path path
 * @return false when the list is full or the path too long
 */
static bool fits(const manifest_t *m, const char *path) {
  return m->count < ASSET_MAX && strlen(path) < ASSET_PATH;
}

bool manifest_add(manifest_t *m, const char *root, const char *path) {
  long n = slurp(root, path);
  if (n < 0 || n == FILE_LIMIT || !fits(m, path))
    return false;
  asset_t *a = &m->list[m->count++];
  a->size = n, a->crc = codec_crc(bytes, (size_t)n), strcpy(a->path, path);
  return true;
}

bool manifest_save(const manifest_t *m, const char *path) {
  FILE *f = fopen(path, "w");
  bool ok = f != NULL;
  for (const asset_t *a = m->list; ok && a < m->list + m->count; ++a)
    ok = fprintf(f, "%08" PRIx32 " %ld %s\n", a->crc, a->size, a->path) > 0;
  return f != NULL && fclose(f) == 0 && ok;
}

/**
 * @brief Read one line of the list
 *
 * @param m list
 * @param line checksum, size and path with spaces between them
 * @return false when something is missing or the list is full
 */
static bool read_line(manifest_t *m, const char *line) {
  if (m->count == ASSET_MAX)
    return false;
  asset_t *a = &m->list[m->count++];
  return sscanf(line, "%8" SCNx32 " %ld %95s", &a->crc, &a->size, a->path) == 3;
}

bool manifest_load(manifest_t *m, const char *path) {
  char line[LINE];
  FILE *f = fopen(path, "r");
  bool ok = f != NULL;
  for (m->count = 0; ok && fgets(line, sizeof(line), f) != NULL;)
    ok = read_line(m, line);
  return f != NULL && fclose(f) == 0 && ok && m->count > 0;
}

asset_state_t manifest_state(const asset_t *a, const char *root) {
  long size = slurp(root, a->path);
  if (size < 0)
    return ASSET_MISSING;
  bool good = size == a->size && codec_crc(bytes, (size_t)size) == a->crc;
  return good ? ASSET_GOOD : ASSET_CHANGED;
}

/**
 * @brief Name a file that is not as it should be
 *
 * @param s state
 * @param path path
 * @param out receives the line
 * @return 1 for a bad file, 0 for a good one
 */
static int name_bad(asset_state_t s, const char *path, FILE *out) {
  if (s != ASSET_GOOD)
    fprintf(out, "%s: %s\n", s == ASSET_MISSING ? "missing" : "changed", path);
  return s != ASSET_GOOD;
}

int manifest_check(const manifest_t *m, const char *root, FILE *out) {
  int bad = 0;
  for (const asset_t *a = m->list; a < m->list + m->count; ++a)
    bad += name_bad(manifest_state(a, root), a->path, out);
  return bad;
}

bool manifest_ready(const char *root, FILE *out) {
  static manifest_t m;
  char full[FULL_PATH];
  snprintf(full, sizeof(full), "%s/%s", root, MANIFEST_FILE);
  if (manifest_load(&m, full))
    return manifest_check(&m, root, out) == 0;
  return fprintf(out, "missing or damaged: %s\n", MANIFEST_FILE), false;
}
