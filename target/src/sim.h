/**
 * @file sim.h
 * @brief Header for the whole state of a level in play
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

#ifndef SIM_H
#define SIM_H

#include "defs.h"
#include "health.h"
#include "level.h"
#include "path.h"
#include "rng.h"
#include <stdbool.h>

// Seconds of one simulation step: 60 steps per second.
#define SIM_DT (1.0f / 60.0f)
// Most things in one level, projectiles included.
#define ENT_MAX 320
// Longest message on the HUD.
#define MESSAGE_MAX 48
// Player size in units.
#define PLAYER_RADIUS 0.3f
#define PLAYER_HEIGHT 1.7f
// Height of the eyes above the feet.
#define PLAYER_EYE 1.5f

/**
 * @brief Things that happened in a step, for sound and effects
 */
typedef enum {
  EV_SHOT = 1,       // The player fired.
  EV_EMPTY = 2,      // The trigger was pulled without ammunition.
  EV_HIT = 4,        // An enemy was hurt.
  EV_KILL = 8,       // An enemy died.
  EV_HURT = 16,      // The player was hurt.
  EV_PICKUP = 32,    // An item was taken.
  EV_DOOR = 64,      // A door or a lift started.
  EV_DENIED = 128,   // A door needs a key, or the exit is locked.
  EV_BOOM = 256,     // A rocket exploded.
  EV_SECRET = 512,   // A secret was found.
  EV_TELEPORT = 1024 // The player was teleported.
} event_t;

/**
 * @brief Whether the level goes on
 */
typedef enum {
  SIM_PLAYING, // The level goes on.
  SIM_DONE,    // The exit was reached.
  SIM_DEAD,    // The player has no health left.
} sim_status_t;

/**
 * @brief One step of player intent
 */
typedef struct {
  float forward; // Forward is 1, backward is -1.
  float strafe;  // Right is 1, left is -1.
  float turn;    // Yaw change in radians.
  float tilt;    // Pitch change in radians.
  bool fire;     // Trigger held.
  bool use;      // Use pressed in this step.
  int weapon;    // Weapon number from 1, 0 keeps the current one.
} cmd_t;

/**
 * @brief The player
 */
typedef struct {
  Vector2 pos;              // Center on the map.
  float z;                  // Height of the feet.
  float vz;                 // Vertical speed.
  float yaw;                // Radians, 0 looks toward smaller y.
  float pitch;              // Radians up or down.
  health_t health;          // Health and armor.
  int ammo[AMMO_COUNT];     // Ammunition by kind.
  bool owned[WEAPON_COUNT]; // Weapons carried.
  int weapon;               // Weapon in hand.
  bool keys[3];             // Red, blue, yellow.
  float cooldown;           // Seconds until the next shot.
} player_t;

/**
 * @brief One enemy, item or projectile
 */
typedef struct {
  kind_t kind;  // What it is, K_NONE when the slot is free.
  Vector2 pos;  // Center on the map.
  float z;      // Height of the feet.
  Vector3 vel;  // Velocity of a projectile, y is height.
  float hp;     // Health left.
  float timer;  // Seconds until the next attack.
  float wind;   // Seconds left before a prepared attack lands.
  float hurt;   // Seconds left of the pain flash.
  float damage; // Damage carried by a projectile.
  bool awake;   // Has noticed the player.
  bool dead;    // A body on the floor.
} ent_t;

/**
 * @brief Counters for the end of the level
 */
typedef struct {
  int kills, enemies;        // Killed and total.
  int items, item_total;     // Taken and total.
  int secrets, secret_total; // Found and total.
  int score;                 // Points.
} tally_t;

/**
 * @brief Everything that changes while a level is played
 */
typedef struct {
  level_t level;             // Map and moving sectors.
  player_t player;           // The player.
  ent_t ents[ENT_MAX];       // Enemies, items and projectiles.
  tally_t tally;             // Counters.
  rng_t rng;                 // The only source of chance.
  field_t nav;               // Steps to the player for every cell.
  bool found[LINEDEF_MAX];   // Secret lines already counted.
  int skill;                 // 0 easy, 1 normal, 2 hard.
  int tick;                  // Steps played.
  sim_status_t status;       // Whether the level goes on.
  unsigned events;           // event_t bits of the last step.
  char message[MESSAGE_MAX]; // Text for the HUD.
  float message_time;        // Seconds left to show it.
} sim_t;

/**
 * @brief Load a level and place everything in it
 *
 * The player keeps nothing. Copy a carried player with sim_carry after this.
 *
 * @param s simulation, about 115 kilobytes, so never a local variable
 * @param path Tiled map file
 * @param skill 0 easy, 1 normal, 2 hard
 * @return true on success
 */
bool sim_load(sim_t *s, const char *path, int skill);

/**
 * @brief Take health, weapons and ammunition from the previous level
 *
 * Keys stay behind, because every level has its own doors.
 *
 * @param s simulation just loaded
 * @param from player at the end of the previous level
 * @return none
 */
void sim_carry(sim_t *s, const player_t *from);

/**
 * @brief Advance everything by SIM_DT
 *
 * Does nothing once the level is done or the player is dead.
 *
 * @param s simulation
 * @param c player intent
 * @return none
 */
void sim_tick(sim_t *s, const cmd_t *c);

/**
 * @brief Show a message on the HUD for a few seconds
 *
 * @param s simulation
 * @param text message
 * @return none
 */
void sim_say(sim_t *s, const char *text);

/**
 * @brief Position of the player's eyes
 *
 * @param s simulation
 * @return point, y is height
 */
Vector3 sim_eye(const sim_t *s);

/**
 * @brief Unit direction the player looks in
 *
 * @param s simulation
 * @return direction, y is height
 */
Vector3 sim_look(const sim_t *s);

#endif // SIM_H
