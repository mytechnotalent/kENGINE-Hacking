/**
 * @file modcheck.c
 * @brief Checks a file before it replaces one of the game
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

#include "modcheck.h"
#include "mapcheck.h"
#include "raylib.h"
#include <stdint.h>
#include <stdio.h>
#include <string.h>

// Bytes at the start of a PNG file up to its height.
#define PNG_HEAD 24

/**
 * @brief Width and height in pixels
 */
typedef struct {
  uint32_t w; // Width.
  uint32_t h; // Height.
} size2_t;

/**
 * @brief Read a number of four bytes, highest byte first, as PNG stores it
 *
 * @param b bytes
 * @return number
 */
static uint32_t big(const uint8_t *b) {
  return (uint32_t)b[0] << 24 | (uint32_t)b[1] << 16 | (uint32_t)b[2] << 8 |
         b[3];
}

/**
 * @brief Read the size of a picture from its first bytes
 *
 * Nothing is unpacked, so a small file cannot fill the memory.
 *
 * @param path PNG file
 * @return size, 0 by 0 when it is no PNG file
 */
static size2_t picture_size(const char *path) {
  uint8_t b[PNG_HEAD] = {0};
  FILE *f = fopen(path, "rb");
  size_t n = f != NULL ? fread(b, 1, sizeof(b), f) : 0;
  bool ok = f != NULL && fclose(f) == 0 && n == sizeof(b) &&
            memcmp(b, "\x89PNG\r\n\x1a\n", 8) == 0;
  return ok ? (size2_t){big(b + 16), big(b + 20)} : (size2_t){0, 0};
}

/**
 * @brief Check a picture
 *
 * @param original picture of the game
 * @param path picture of the mod
 * @return NULL or the reason
 */
static const char *check_picture(const char *original, const char *path) {
  size2_t want = picture_size(original), have = picture_size(path);
  if (have.w != want.w || have.h != want.h)
    return TextFormat("must be a PNG of %u by %u pixels", want.w, want.h);
  Image image = LoadImage(path);
  bool ok = IsImageValid(image);
  return UnloadImage(image), ok ? NULL : "is a damaged picture";
}

/**
 * @brief Length of a sound
 *
 * @param path sound file
 * @return seconds, 0 when it cannot be loaded
 */
static float seconds_of(const char *path) {
  Wave w = LoadWave(path);
  float s = IsWaveValid(w) ? (float)w.frameCount / (float)w.sampleRate : 0.0f;
  return UnloadWave(w), s;
}

/**
 * @brief Check a sound
 *
 * @param path sound of the mod
 * @return NULL or the reason
 */
static const char *check_sound(const char *path) {
  float s = seconds_of(path);
  if (s > MOD_SECONDS)
    return "is longer than 10 seconds";
  return s > 0.0f ? NULL : "is no sound in the OGG format";
}

/**
 * @brief Check a map
 *
 * @param path map of the mod
 * @return NULL or the reason
 */
static const char *check_map(const char *path) {
  static char why[MAPCHECK_TEXT];
  return mapcheck_file(path, why) ? NULL : why;
}

/**
 * @brief Check a file by the kind of the original
 *
 * @param original file of the game
 * @param path file of the mod
 * @return NULL or the reason
 */
static const char *check_kind(const char *original, const char *path) {
  if (IsFileExtension(original, ".png"))
    return check_picture(original, path);
  if (IsFileExtension(original, ".ogg"))
    return check_sound(path);
  return IsFileExtension(original, ".json") ? check_map(path) : "is not used";
}

const char *modcheck_problem(const char *original, const char *path) {
  if (GetFileLength(path) > MOD_FILE_MAX)
    return "is larger than 4 megabytes";
  return check_kind(original, path);
}
