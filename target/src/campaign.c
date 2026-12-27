/**
 * @file campaign.c
 * @brief The list of levels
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

#include "campaign.h"
#include <stddef.h>

const stage_t CAMPAIGN[CAMPAIGN_COUNT] = {
    {"The Gatehouse", "assets/maps/level1.json", 60, "walk, doors, a key"},
    {"The Cisterns", "assets/maps/level2.json", 105, "pits and a lift"},
    {"The Foundry", "assets/maps/level3.json", 135, "two keys, crossfire"},
    {"The Archive", "assets/maps/level4.json", 175, "shelves, a teleporter"},
    {"The Pit", "assets/maps/level5.json", 210, "three keys, big fights"},
    {"The Warden", "assets/maps/level6.json", 90, "the last guard"},
};

// The campaign that comes with the game, and the one that is played.
static const campaign_t MAIN = {"", "The Keep", CAMPAIGN, CAMPAIGN_COUNT};
static const campaign_t *now = &MAIN;

const campaign_t *campaign_main(void) { return &MAIN; }

const campaign_t *campaign_now(void) { return now; }

void campaign_use(const campaign_t *c) { now = c != NULL ? c : &MAIN; }
