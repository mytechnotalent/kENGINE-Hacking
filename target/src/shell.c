/**
 * @file shell.c
 * @brief The screens around the game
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

#include "shell.h"
#include "menu.h"
#include <stddef.h>

// Rows of every menu screen.
static const row_t ROWS[SCR_COUNT][ROWS_MAX + 1] = {
    [SCR_TITLE] = {{"New game", SCR_SKILL, CMD_NONE},
                   {"Load game", SCR_LOAD, CMD_NONE},
                   {"Map packs", SCR_PACKS, CMD_NONE},
                   {"Watch demo", SCR_TITLE, CMD_DEMO},
                   {"Options", SCR_OPTIONS, CMD_NONE},
                   {"Credits", SCR_CREDITS, CMD_NONE},
                   {"Quit", SCR_TITLE, CMD_QUIT}},
    [SCR_SKILL] = {{"Easy", SCR_INTRO, CMD_NEW},
                   {"Normal", SCR_INTRO, CMD_NEW},
                   {"Hard", SCR_INTRO, CMD_NEW}},
    [SCR_LOAD] = {{"Slot 1", SCR_LOAD, CMD_LOAD},
                  {"Slot 2", SCR_LOAD, CMD_LOAD},
                  {"Slot 3", SCR_LOAD, CMD_LOAD}},
    [SCR_SAVE] = {{"Slot 1", SCR_SAVE, CMD_SAVE},
                  {"Slot 2", SCR_SAVE, CMD_SAVE},
                  {"Slot 3", SCR_SAVE, CMD_SAVE}},
    [SCR_OPTIONS] = {{"Volume", SCR_OPTIONS, CMD_NONE},
                     {"Mouse speed", SCR_OPTIONS, CMD_NONE},
                     {"View angle", SCR_OPTIONS, CMD_NONE},
                     {"Fullscreen", SCR_OPTIONS, CMD_NONE},
                     {"Keys", SCR_KEYS, CMD_NONE}},
    [SCR_KEYS] = {{"Forward", SCR_KEYS, CMD_BIND},
                  {"Backward", SCR_KEYS, CMD_BIND},
                  {"Step left", SCR_KEYS, CMD_BIND},
                  {"Step right", SCR_KEYS, CMD_BIND},
                  {"Turn left", SCR_KEYS, CMD_BIND},
                  {"Turn right", SCR_KEYS, CMD_BIND},
                  {"Fire", SCR_KEYS, CMD_BIND},
                  {"Use", SCR_KEYS, CMD_BIND}},
    [SCR_PAUSE] = {{"Resume", SCR_PLAY, CMD_NONE},
                   {"Save game", SCR_SAVE, CMD_NONE},
                   {"Load game", SCR_LOAD, CMD_NONE},
                   {"Options", SCR_OPTIONS, CMD_NONE},
                   {"Leave game", SCR_TITLE, CMD_NONE}},
    [SCR_DEAD] = {{"Try again", SCR_PLAY, CMD_RETRY},
                  {"Load game", SCR_LOAD, CMD_NONE},
                  {"Leave game", SCR_TITLE, CMD_NONE}},
    [SCR_PACKS] = {{"Main campaign", SCR_PACKS, CMD_PACK},
                   {"Pack 1", SCR_PACKS, CMD_PACK},
                   {"Pack 2", SCR_PACKS, CMD_PACK},
                   {"Pack 3", SCR_PACKS, CMD_PACK},
                   {"Pack 4", SCR_PACKS, CMD_PACK},
                   {"Pack 5", SCR_PACKS, CMD_PACK}},
};
// Titles of the menu screens.
static const char *const TITLES[SCR_COUNT] = {
    [SCR_TITLE] = "kENGINE",   [SCR_SKILL] = "How brave?",
    [SCR_LOAD] = "Load game",  [SCR_SAVE] = "Save game",
    [SCR_OPTIONS] = "Options", [SCR_KEYS] = "Keys",
    [SCR_PAUSE] = "Paused",    [SCR_DEAD] = "You died",
    [SCR_PACKS] = "Map packs"};

const row_t *shell_rows(screen_t s, int *count) {
  *count = 0;
  while (ROWS[s][*count].text != NULL)
    ++*count;
  return ROWS[s];
}

const char *shell_title(screen_t s) {
  return TITLES[s] == NULL ? "" : TITLES[s];
}

screen_t shell_next(screen_t s) {
  if (s == SCR_ENDING)
    return SCR_CREDITS;
  return s == SCR_CREDITS ? SCR_TITLE : SCR_PLAY;
}

void shell_go(shell_t *s, screen_t to) {
  s->screen = to, s->pick = 0;
  if (to == SCR_PLAY || to == SCR_TITLE || to == SCR_DEAD)
    s->playing = to == SCR_PLAY;
}

/**
 * @brief Screen that Escape leads to
 *
 * @param s shell
 * @return screen
 */
static screen_t parent(const shell_t *s) {
  if (s->screen == SCR_KEYS)
    return SCR_OPTIONS;
  if (s->screen == SCR_PAUSE)
    return SCR_PLAY;
  return s->playing ? SCR_PAUSE : SCR_TITLE;
}

/**
 * @brief Follow the picked row
 *
 * @param s shell
 * @param r row
 * @return command of the row
 */
static command_t follow(shell_t *s, const row_t *r) {
  if (r->to != s->screen)
    shell_go(s, r->to);
  return r->command;
}

/**
 * @brief Whether the left and right keys change an option
 *
 * @param s shell
 * @param p keys
 * @return CMD_CHANGE or CMD_NONE
 */
static command_t change(const shell_t *s, press_t p) {
  return s->screen == SCR_OPTIONS && p.step != 0 ? CMD_CHANGE : CMD_NONE;
}

command_t shell_input(shell_t *s, press_t p, int *row) {
  int count;
  const row_t *rows = shell_rows(s->screen, &count);
  *row = s->pick = menu_move(s->pick, count, p.move);
  if (p.back)
    shell_go(s, parent(s));
  return p.enter && !p.back ? follow(s, &rows[s->pick]) : change(s, p);
}
