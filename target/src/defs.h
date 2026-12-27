/**
 * @file defs.h
 * @brief Header for weapon, enemy and item tables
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

#ifndef DEFS_H
#define DEFS_H

/**
 * @brief Kinds of ammunition
 */
typedef enum {
  AMMO_BULLETS, // Pistol and chaingun.
  AMMO_SHELLS,  // Shotgun.
  AMMO_ROCKETS, // Launcher.
  AMMO_COUNT,   // Number of kinds.
} ammo_t;

/**
 * @brief Weapons in selection order
 */
typedef enum {
  WEAPON_PISTOL,   // Accurate and weak.
  WEAPON_SHOTGUN,  // Many pellets, short range.
  WEAPON_CHAINGUN, // Fast.
  WEAPON_LAUNCHER, // Slow rockets that explode.
  WEAPON_COUNT,    // Number of weapons.
} weapon_id_t;

/**
 * @brief Everything that can stand or fly in a level
 */
typedef enum {
  K_NONE,       // Free slot.
  K_GRUNT,      // Soldier with a pistol.
  K_HOUND,      // Fast biter.
  K_IMP,        // Throws fireballs.
  K_GUNNER,     // Soldier with a chaingun.
  K_BRUTE,      // Slow, strong, close range.
  K_WARLOCK,    // Fast fireballs from far away.
  K_BOSS,       // Guards the last exit.
  K_MEDKIT,     // Health.
  K_ARMOR,      // Armor.
  K_BULLETS,    // Bullets.
  K_SHELLS,     // Shells.
  K_ROCKETS,    // Rockets.
  K_SHOTGUN,    // Weapon with some shells.
  K_CHAINGUN,   // Weapon with some bullets.
  K_LAUNCHER,   // Weapon with some rockets.
  K_KEY_RED,    // Opens red doors.
  K_KEY_BLUE,   // Opens blue doors.
  K_KEY_YELLOW, // Opens yellow doors.
  K_FIREBALL,   // Enemy projectile.
  K_ROCKET,     // Player projectile.
  K_COUNT,      // Number of kinds.
} kind_t;

/**
 * @brief How one weapon behaves
 */
typedef struct {
  const char *name; // Name on the HUD.
  ammo_t ammo;      // Ammunition used, one per shot.
  int pellets;      // Rays or projectiles per shot.
  float damage;     // Damage per pellet.
  float spread;     // Largest sideways angle in radians.
  float cooldown;   // Seconds between shots.
  float speed;      // Projectile speed, 0 for an instant hit.
} weapon_def_t;

/**
 * @brief How one kind of thing behaves
 */
typedef struct {
  const char *type; // Object type in the Tiled map, NULL when never placed.
  float hp;         // Health at the start.
  float speed;      // Walking speed in units per second.
  float range;      // Attack distance in units.
  float damage;     // Damage per attack.
  float cooldown;   // Seconds between attacks.
  float shot;       // Projectile speed, 0 for an instant attack.
  float radius;     // Half width in units.
  float height;     // Height in units.
  int amount;       // What an item gives, or the score for a kill.
} kind_def_t;

/**
 * @brief Table of weapons, indexed by weapon_id_t
 */
extern const weapon_def_t WEAPONS[WEAPON_COUNT];

/**
 * @brief Table of kinds, indexed by kind_t
 */
extern const kind_def_t KINDS[K_COUNT];

/**
 * @brief Largest amount of each ammunition, indexed by ammo_t
 */
extern const int AMMO_MAX[AMMO_COUNT];

/**
 * @brief Find a kind by its Tiled object type
 *
 * @param type type name
 * @return kind, K_NONE when unknown
 */
kind_t kind_find(const char *type);

/**
 * @brief Whether a kind is an enemy
 *
 * @param k kind
 * @return true for K_GRUNT to K_BOSS
 */
int kind_is_enemy(kind_t k);

/**
 * @brief Whether a kind is an item
 *
 * @param k kind
 * @return true for K_MEDKIT to K_KEY_YELLOW
 */
int kind_is_item(kind_t k);

#endif // DEFS_H
