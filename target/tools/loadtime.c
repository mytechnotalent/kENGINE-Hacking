/**
 * @file loadtime.c
 * @brief Measures how long loading takes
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

#include "audio.h"
#include "campaign.h"
#include "canvas.h"
#include "frametime.h"
#include "hud.h"
#include "laps.h"
#include "polish_draw.h"
#include "sprites.h"
#include "stopwatch.h"
#include "textfile.h"
#include "world.h"
#include <stdio.h>

// How often every level is loaded.
#define TIMES 101

// Level in play.
static sim_t sim;
// Text of a map.
static char text[512 * 1024];
// A map.
static tiled_map_t map;

/**
 * @brief Read the text of a map
 *
 * @param path file
 * @return none
 */
static void read_text(const char *path) { file_read(path, text, sizeof(text)); }

/**
 * @brief Turn the text that was read last into a map
 *
 * @param path not used
 * @return none
 */
static void parse(const char *path) { (void)path, tiled_load(&map, text); }

/**
 * @brief Load a level completely, as the game does
 *
 * @param path file
 * @return none
 */
static void load(const char *path) { sim_load(&sim, path, 1); }

/**
 * @brief Repeat some work and return the time in the middle
 *
 * @param work work
 * @param path file
 * @return median in milliseconds
 */
static float middle(void (*work)(const char *), const char *path) {
  float ms[TIMES];
  for (int i = 0; i < TIMES; ++i) {
    double start = watch_ms();
    work(path), ms[i] = (float)(watch_ms() - start);
  }
  return pace_of(ms, TIMES), ms[TIMES / 2];
}

/**
 * @brief Measure one level
 *
 * @param s level of the campaign
 * @return none
 */
static void level(const stage_t *s) {
  double start = watch_ms();
  load(s->file);
  float first = (float)(watch_ms() - start), all = middle(load, s->file);
  float read = middle(read_text, s->file), turn = middle(parse, s->file);
  printf("%-14s %8.2f %8.2f %8.2f %8.2f\n", s->name, first, read, turn, all);
}

/**
 * @brief Load every sound once more while the sound device is already open
 *
 * @param none
 * @return none
 */
static void decode(void) {
  FilePathList l = LoadDirectoryFilesEx("assets/sfx", ".ogg", false);
  for (unsigned i = 0; i < l.count; ++i)
    UnloadSound(LoadSound(l.paths[i]));
  UnloadDirectoryFiles(l);
}

/**
 * @brief Load the sounds with the sound device, and then without it
 *
 * @param l laps
 * @return true on success
 */
static bool sounds(laps_t *l) {
  bool ok = audio_load();
  ok = polish_load() && ok;
  laps_mark(l, "sound device and sounds", watch_ms());
  return decode(), laps_mark(l, "only the sounds, again", watch_ms()), ok;
}

/**
 * @brief Load sounds and pictures as the game does, lap by lap
 *
 * @param l laps
 * @return true on success
 */
static bool start_up(laps_t *l) {
  laps_start(l, watch_ms());
  bool ok = canvas_open();
  laps_mark(l, "graphics card, no window", watch_ms());
  ok = sounds(l) && ok && world_load("assets/tiles.png");
  ok = ok && sprites_load() && hud_load(), canvas_wait();
  return laps_mark(l, "pictures", watch_ms()), ok;
}

/**
 * @brief Print laps
 *
 * @param l laps
 * @return none
 */
static void print(const laps_t *l) {
  for (int i = 0; i < l->count; ++i)
    printf("%-26s %8.1f\n", l->name[i], l->ms[i]);
  printf("%-26s %8.1f\n", "together", laps_total(l));
}

/**
 * @brief Print the start and then all levels
 *
 * @param none
 * @return 0 on success
 */
int main(void) {
  laps_t l;
  bool ok = start_up(&l);
  print(&l), puts("\nlevel             first     read    parse    whole");
  for (int i = 0; i < CAMPAIGN_COUNT; ++i)
    level(&CAMPAIGN[i]);
  return audio_unload(), !ok;
}
