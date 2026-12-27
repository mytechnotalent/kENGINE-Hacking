/**
 * @file packs.h
 * @brief Header for map packs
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

#ifndef PACKS_H
#define PACKS_H

#include "campaign.h"
#include "mapcheck.h"
#include "safepath.h"
#include <stdio.h>

// Folder of the packs inside the user folder, and those of the game.
#define PACKS_FOLDER "packs"
#define PACKS_SHIPPED "assets/packs"
// The list inside a pack.
#define PACK_FILE "pack.cfg"
// Most packs, and most levels in one of them.
#define PACKS_MAX 5
#define PACK_LEVELS 8
// Longest folder name and longest title, with their ends.
#define PACK_ID 24
#define PACK_TITLE 32

/**
 * @brief One map pack
 */
typedef struct {
  char id[PACK_ID];                     // Name of the folder.
  char name[PACK_TITLE];                // Name for the player.
  char titles[PACK_LEVELS][PACK_TITLE]; // Names of the levels.
  char folder[SAFE_PATH];               // Full name of the folder.
  char files[PACK_LEVELS][SAFE_PATH];   // Full names of the maps.
  stage_t stages[PACK_LEVELS];          // The levels for the campaign.
  campaign_t campaign;                  // What campaign_use receives.
  char why[MAPCHECK_TEXT * 2];          // First problem, empty when it is fine.
} pack_t;

/**
 * @brief Read the list of a pack and check every map in it
 *
 * @param p pack, filled in, must stay where it is as long as it is played
 * @param home folder that holds the folder of the pack
 * @param id name of the folder
 * @return true when the pack can be played, otherwise p->why says why not
 */
bool pack_load(pack_t *p, const char *home, const char *id);

/**
 * @brief Find the packs of the game, then those of the player
 *
 * @param shipped folder with the packs of the game
 * @param user folder with the packs of the player, need not exist
 * @return number of packs, the damaged ones included
 */
int packs_open(const char *shipped, const char *user);

/**
 * @brief One pack
 *
 * @param i number from 0
 * @return pack, NULL when there is none
 */
const pack_t *packs_get(int i);

/**
 * @brief Campaign with a certain short name
 *
 * @param id name of a folder, "" for the main campaign
 * @return campaign, NULL when there is no such pack or it cannot be played
 */
const campaign_t *packs_campaign(const char *id);

/**
 * @brief Print every pack with its levels or its problem
 *
 * @param out receives the lines
 * @return number of packs that cannot be played
 */
int packs_report(FILE *out);

#endif // PACKS_H
