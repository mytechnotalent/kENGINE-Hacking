/**
 * @file selfcheck.c
 * @brief A check of the program without a window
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

#include "selfcheck.h"
#include "bot.h"
#include "manifest.h"
#include "packs.h"
#include "paths.h"
#include "raylib.h"
#include "savegame.h"
#include "tape.h"
#include "version.h"
#include <stdio.h>
#include <string.h>

// Number of pictures and sounds the game loads.
#define PICTURES 14
#define SOUNDS 16

// Most steps in one level: ten minutes with 60 steps per second.
#define STEPS_MAX (10 * 60 * 60)

// Their names, without folder and ending.
static const char *const PICTURE[PICTURES] = {
    "tiles",   "items", "grunt",  "hound",   "imp",      "gunner",   "brute",
    "warlock", "boss",  "pistol", "shotgun", "chaingun", "launcher", "icon"};
static const char *const SOUND[SOUNDS] = {
    "pistol", "shotgun",  "chaingun", "launcher", "empty",  "hit",
    "kill",   "hurt",     "pickup",   "door",     "denied", "boom",
    "secret", "teleport", "click",    "step"};
// Run and level that are loaded to try a map and a save.
static flow_t flow;
static sim_t sim;
// The player of the check.
static bot_t bot;

/**
 * @brief Try to load a picture
 *
 * @param name name without folder and ending
 * @return 1 when it worked, 0 otherwise
 */
static int try_picture(const char *name) {
  Image image = LoadImage(TextFormat("assets/%s.png", name));
  int ok = IsImageValid(image) ? 1 : 0;
  UnloadImage(image);
  return ok;
}

/**
 * @brief Try to load a sound
 *
 * @param name name without folder and ending
 * @return 1 when it worked, 0 otherwise
 */
static int try_sound(const char *name) {
  Wave wave = LoadWave(TextFormat("assets/sfx/%s.ogg", name));
  int ok = IsWaveValid(wave) ? 1 : 0;
  UnloadWave(wave);
  return ok;
}

/**
 * @brief Try to load every map of the campaign
 *
 * @param none
 * @return number of maps that worked
 */
static int try_levels(void) {
  int ok = 0;
  for (int i = 0; i < CAMPAIGN_COUNT; ++i)
    ok += sim_load(&sim, CAMPAIGN[i].file, 1) ? 1 : 0;
  return ok;
}

files_t selfcheck_needed(void) {
  return (files_t){PICTURES, SOUNDS, CAMPAIGN_COUNT};
}

files_t selfcheck_found(void) {
  files_t f = {0, 0, try_levels()};
  for (int i = 0; i < PICTURES; ++i)
    f.pictures += try_picture(PICTURE[i]);
  for (int i = 0; i < SOUNDS; ++i)
    f.sounds += try_sound(SOUND[i]);
  return f;
}

/**
 * @brief Load every file and print the counts
 *
 * @param none
 * @return true when nothing is missing
 */
static bool check_files(void) {
  files_t need = selfcheck_needed(), have = selfcheck_found();
  printf("pictures: %d of %d\n", have.pictures, need.pictures);
  printf("sounds: %d of %d\n", have.sounds, need.sounds);
  printf("levels: %d of %d\n", have.levels, need.levels);
  return manifest_ready(".", stdout) && memcmp(&need, &have, sizeof(need)) == 0;
}

bool selfcheck_saves(void) {
  const char *path = paths_user("check.sav");
  flow_new(&flow, 1);
  bool ok = flow_enter(&flow, &sim) && save_write(path, &flow, &sim) &&
            save_write(path, &flow, &sim) && save_read(path, &flow, &sim);
  return remove(path) == 0 && ok;
}

/**
 * @brief Try to save and print the user folder and the result
 *
 * @param none
 * @return true when saving works
 */
static bool check_saves(void) {
  bool ok = selfcheck_saves();
  printf("user folder: %s\nsaving: %s\n", paths_user(""), ok ? "ok" : "FAILED");
  return ok;
}

/**
 * @brief Let the bot decide and play one step
 *
 * @param none
 * @return none
 */
static void play_step(void) {
  cmd_t c = bot_think(&bot, &sim);
  tape_step(&c), sim_tick(&sim, &c);
}

/**
 * @brief Let the bot play the current level of the run
 *
 * @param none
 * @return true when it reached the exit
 */
static bool finish_level(void) {
  bool ok = flow_enter(&flow, &sim);
  bot = (bot_t){0};
  while (ok && sim.status == SIM_PLAYING && sim.tick < STEPS_MAX)
    play_step();
  return ok && sim.status == SIM_DONE;
}

int selfcheck_play(const campaign_t *c) {
  int done = 0;
  campaign_use(c), flow_new(&flow, 1);
  while (done < campaign_now()->count && finish_level())
    flow_finish(&flow, &sim), ++done;
  return campaign_use(NULL), done;
}

/**
 * @brief Let the bot play a campaign and print how far it came
 *
 * @param c campaign, NULL for the main one
 * @param name word for the output
 * @param count number of levels
 * @return true when it finished the campaign
 */
static bool check_play(const campaign_t *c, const char *name, int count) {
  int done = selfcheck_play(c);
  printf("%s: %d of %d levels finished in %d steps\n", name, done, count,
         flow.ticks);
  return done == count;
}

/**
 * @brief Let the bot play one pack
 *
 * @param p pack
 * @return true when nothing is wrong with it and all levels were finished
 */
static bool check_pack(const pack_t *p) {
  bool ok = p->why[0] == '\0';
  ok ? (void)0 : (void)printf("%s: %s\n", p->id, p->why);
  return ok && check_play(&p->campaign, p->id, p->campaign.count);
}

/**
 * @brief Check the packs that come with the game
 *
 * @param none
 * @return true when there is one and all can be finished
 */
static bool check_packs(void) {
  int n = packs_open(PACKS_SHIPPED, "");
  bool ok = n > 0;
  for (int i = 0; i < n; ++i)
    ok = check_pack(packs_get(i)) && ok;
  return ok;
}

/**
 * @brief Let the bot play everything that comes with the game
 *
 * @param none
 * @return true when all levels can be finished
 */
static bool check_plays(void) {
  bool ok = check_play(NULL, "campaign", CAMPAIGN_COUNT);
  return check_packs() && ok;
}

/**
 * @brief Record the first level, and play the demo
 *
 * @param none
 * @return true when both ended in the same way
 */
static bool check_demo(void) {
  const char *path = paths_user("check.dem");
  flow_new(&flow, 1), tape_record(&flow);
  bool ok = finish_level();
  tape_end(&sim, path);
  ok = tape_report(path, stdout) && ok;
  return remove(path) == 0 && ok;
}

int selfcheck_run(void) {
  printf("%s\nworking folder: %s\n", VERSION_TITLE, GetWorkingDirectory());
  bool ok = check_files();
  ok = check_saves() && ok, ok = check_plays() && ok, ok = check_demo() && ok;
  puts(ok ? "check: ok" : "check: FAILED");
  return ok ? 0 : 1;
}
