/**
 * @file polish.h
 * @brief Header for effects that only listen to the game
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

#ifndef POLISH_H
#define POLISH_H

#include "sim.h"

// Most sparks in the air. A new one replaces the oldest.
#define SPARK_MAX 64
// Seconds a spark lives.
#define SPARK_TIME 0.35f
// Distance between two footsteps in units.
#define STRIDE 2.0f

/**
 * @brief One glowing dot
 */
typedef struct {
  Vector3 pos; // Place, y is height.
  Vector3 vel; // Units per second.
  float life;  // Seconds left, 0 when unused.
} spark_t;

/**
 * @brief Everything the effects remember between steps
 */
typedef struct {
  float shake;               // Strength of the shaking, 0 to 1.
  float red;                 // Strength of the red flash, 0 to 1.
  float white;               // Strength of the white flash, 0 to 1.
  float walked;              // Units since the last footstep.
  bool footstep;             // A foot touched the floor in the last step.
  Vector2 last;              // Place of the player one step earlier.
  float body;                // Health plus armor one step earlier.
  bool rocket[ENT_MAX];      // Slots that held a rocket one step earlier.
  spark_t sparks[SPARK_MAX]; // Sparks.
  int next;                  // Slot of the next spark.
  int clock;                 // Steps, moves the shaking.
  rng_t rng;                 // Chance for the effects only.
} polish_t;

/**
 * @brief Forget every effect, at the start of a level and after loading
 *
 * @param p effects
 * @param s simulation
 * @return none
 */
void polish_reset(polish_t *p, const sim_t *s);

/**
 * @brief Listen to one step of the simulation
 *
 * The simulation is read and never changed.
 *
 * @param p effects
 * @param s simulation after the step
 * @param chance copy of s->rng from before the step, to find the pellets again
 * @return none
 */
void polish_step(polish_t *p, const sim_t *s, rng_t chance);

/**
 * @brief Move a camera a little while the screen shakes
 *
 * @param p effects
 * @param c camera
 * @return the same camera when nothing shakes
 */
Camera3D polish_camera(const polish_t *p, Camera3D c);

#endif // POLISH_H
