/**
 * @file campaign.h
 * @brief Header for the list of levels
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

#ifndef CAMPAIGN_H
#define CAMPAIGN_H

// Number of levels of the main campaign.
#define CAMPAIGN_COUNT 6

/**
 * @brief One level of the campaign
 */
typedef struct {
  const char *name; // Name for the player.
  const char *file; // Tiled map.
  int par;          // Seconds a good run takes.
  const char *idea; // What the level teaches.
} stage_t;

/**
 * @brief Levels that belong together
 */
typedef struct {
  const char *id;        // Short name for files, empty for the main campaign.
  const char *name;      // Name for the player.
  const stage_t *stages; // Levels in playing order.
  int count;             // Number of levels.
} campaign_t;

/**
 * @brief The levels of the main campaign in playing order
 */
extern const stage_t CAMPAIGN[CAMPAIGN_COUNT];

/**
 * @brief The campaign that the game was made for
 *
 * @param none
 * @return campaign with an empty short name
 */
const campaign_t *campaign_main(void);

/**
 * @brief The campaign that is being played
 *
 * @param none
 * @return campaign, the main one until another one is chosen
 */
const campaign_t *campaign_now(void);

/**
 * @brief Choose the campaign to play
 *
 * @param c campaign that stays in memory, NULL for the main one
 * @return none
 */
void campaign_use(const campaign_t *c);

#endif // CAMPAIGN_H
