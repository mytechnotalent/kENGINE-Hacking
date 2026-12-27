/**
 * @file defs.c
 * @brief Weapon, enemy and item tables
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

#include "defs.h"
#include <stddef.h>
#include <string.h>

const weapon_def_t WEAPONS[WEAPON_COUNT] = {
    {"pistol", AMMO_BULLETS, 1, 12.0f, 0.01f, 0.35f, 0.0f},
    {"shotgun", AMMO_SHELLS, 7, 9.0f, 0.09f, 0.90f, 0.0f},
    {"chaingun", AMMO_BULLETS, 1, 11.0f, 0.04f, 0.10f, 0.0f},
    {"launcher", AMMO_ROCKETS, 1, 90.0f, 0.0f, 0.80f, 14.0f},
};

const kind_def_t KINDS[K_COUNT] = {
    [K_NONE] = {NULL, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    [K_GRUNT] = {"enemy_grunt", 30, 1.8f, 9, 6, 1.6f, 0, 0.35f, 1.7f, 100},
    [K_HOUND] = {"enemy_hound", 40, 3.6f, 1.1f, 9, 0.9f, 0, 0.4f, 1.1f, 150},
    [K_IMP] = {"enemy_imp", 55, 2.0f, 12, 10, 1.8f, 7, 0.35f, 1.7f, 200},
    [K_GUNNER] = {"enemy_gunner", 70, 1.8f, 11, 5, 0.6f, 0, 0.35f, 1.7f, 300},
    [K_BRUTE] = {"enemy_brute", 160, 2.4f, 1.3f, 22, 1.2f, 0, 0.45f, 1.9f, 400},
    [K_WARLOCK] = {"enemy_warlock", 110, 2.2f, 14, 14, 1.3f, 10, 0.4f, 1.8f,
                   500},
    [K_BOSS] = {"enemy_boss", 900, 2.0f, 16, 18, 1.4f, 9, 0.8f, 2.8f, 5000},
    [K_MEDKIT] = {"item_health", 0, 0, 0, 0, 0, 0, 0.4f, 0.5f, 25},
    [K_ARMOR] = {"item_armor", 0, 0, 0, 0, 0, 0, 0.4f, 0.5f, 50},
    [K_BULLETS] = {"item_bullets", 0, 0, 0, 0, 0, 0, 0.4f, 0.4f, 20},
    [K_SHELLS] = {"item_shells", 0, 0, 0, 0, 0, 0, 0.4f, 0.4f, 8},
    [K_ROCKETS] = {"item_rockets", 0, 0, 0, 0, 0, 0, 0.4f, 0.4f, 4},
    [K_SHOTGUN] = {"item_shotgun", 0, 0, 0, 0, 0, 0, 0.4f, 0.4f, 8},
    [K_CHAINGUN] = {"item_chaingun", 0, 0, 0, 0, 0, 0, 0.4f, 0.4f, 40},
    [K_LAUNCHER] = {"item_launcher", 0, 0, 0, 0, 0, 0, 0.4f, 0.4f, 6},
    [K_KEY_RED] = {"key_red", 0, 0, 0, 0, 0, 0, 0.4f, 0.4f, 0},
    [K_KEY_BLUE] = {"key_blue", 0, 0, 0, 0, 0, 0, 0.4f, 0.4f, 0},
    [K_KEY_YELLOW] = {"key_yellow", 0, 0, 0, 0, 0, 0, 0.4f, 0.4f, 0},
    [K_FIREBALL] = {NULL, 0, 0, 0, 0, 0, 0, 0.15f, 0.3f, 0},
    [K_ROCKET] = {NULL, 0, 0, 0, 0, 0, 0, 0.1f, 0.2f, 0},
};

const int AMMO_MAX[AMMO_COUNT] = {200, 50, 30};

kind_t kind_find(const char *type) {
  for (int k = K_NONE + 1; k < K_COUNT; ++k)
    if (KINDS[k].type != NULL && strcmp(KINDS[k].type, type) == 0)
      return (kind_t)k;
  return K_NONE;
}

int kind_is_enemy(kind_t k) { return k >= K_GRUNT && k <= K_BOSS; }

int kind_is_item(kind_t k) { return k >= K_MEDKIT && k <= K_KEY_YELLOW; }
