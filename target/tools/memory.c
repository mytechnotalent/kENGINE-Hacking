/**
 * @file memory.c
 * @brief Shows what fills the memory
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

#include "canvas.h"
#include "memuse.h"
#include "sim.h"
#include "sprites.h"
#include "world.h"
#include <stdio.h>

// The largest level file.
#define LEVEL "assets/maps/level5.json"

// Level in play.
static sim_t sim;

/**
 * @brief Print one row in kilobytes
 *
 * @param name name
 * @param disk bytes on the disk
 * @param memory bytes in memory
 * @return none
 */
static void row(const char *name, size_t disk, size_t memory) {
  printf("%-28s %9.1f %9.1f\n", name, (double)disk / 1024.0,
         (double)memory / 1024.0);
}

/**
 * @brief Bytes of a picture after it was unpacked
 *
 * @param path file
 * @return bytes
 */
static size_t picture_size(const char *path) {
  Image i = LoadImage(path);
  size_t n = (size_t)GetPixelDataSize(i.width, i.height, i.format);
  return UnloadImage(i), n;
}

/**
 * @brief Bytes of a sound after it was unpacked for the sound device
 *
 * @param path file
 * @return bytes
 */
static size_t sound_size(const char *path) {
  Sound s = LoadSound(path);
  size_t frame = s.stream.channels * s.stream.sampleSize / 8;
  size_t n = s.frameCount * frame;
  return UnloadSound(s), n;
}

/**
 * @brief Print one file and add it to the sums
 *
 * @param path file
 * @param size function that unpacks one file
 * @param disk sum on the disk
 * @param memory sum in memory
 * @return none
 */
static void one(const char *path, size_t (*size)(const char *), size_t *disk,
                size_t *memory) {
  size_t d = (size_t)GetFileLength(path), m = size(path);
  row(path, d, m), *disk += d, *memory += m;
}

/**
 * @brief Print every file of one kind and their sum
 *
 * @param ending file name ending
 * @param size function that unpacks one file
 * @return none
 */
static void files(const char *ending, size_t (*size)(const char *)) {
  FilePathList l = LoadDirectoryFilesEx("assets", ending, true);
  size_t disk = 0, memory = 0;
  for (unsigned i = 0; i < l.count; ++i)
    one(l.paths[i], size, &disk, &memory);
  row("sum", disk, memory), UnloadDirectoryFiles(l);
}

/**
 * @brief Print the parts of a level in play
 *
 * @param none
 * @return none
 */
static void state(void) {
  row("whole level in play", 0, sizeof(sim));
  row("  map", 0, sizeof(sim.level.map));
  row("  moving sectors", 0, sizeof(sim.level) - sizeof(sim.level.map));
  row("  enemies and items", 0, sizeof(sim.ents));
  row("  steps to the player", 0, sizeof(sim.nav));
}

/**
 * @brief Print the most memory used so far
 *
 * @param when what has happened
 * @return none
 */
static void peak(const char *when) {
  printf("%-28s %19.1f\n", when, memuse_mb(memuse_peak()));
}

/**
 * @brief Load the pictures of the level and the largest map
 *
 * @param none
 * @return true on success
 */
static bool load(void) {
  return world_load("assets/tiles.png") && sprites_load() &&
         sim_load(&sim, LEVEL, 1);
}

/**
 * @brief Load what the game loads and look at the peak after each part
 *
 * @param none
 * @return true on success
 */
static bool grow(void) {
  peak("program started");
  bool ok = canvas_open();
  peak("graphics card connected");
  ok = ok && load();
  peak("pictures and level 5 loaded"), InitAudioDevice();
  return peak("sound device opened"), ok;
}

/**
 * @brief Show the growth, then every file and the level
 *
 * @param none
 * @return 0 on success
 */
int main(void) {
  puts("most memory so far                            MB");
  bool ok = grow();
  puts("\nin kilobytes                 on disk in memory");
  files(".png", picture_size), files(".ogg", sound_size), state();
  return CloseAudioDevice(), !ok;
}
