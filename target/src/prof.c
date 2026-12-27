/**
 * @file prof.c
 * @brief Named zones that measure where the time goes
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

#include "prof.h"
#include "stopwatch.h"
#include <stddef.h>
#include <string.h>

// Most zones open at the same time.
#define DEPTH_MAX 16

/**
 * @brief A zone that was entered and not yet left
 */
typedef struct {
  zone_t *zone; // Zone, NULL when no place was left for it.
  double start; // Clock when it was entered.
} open_t;

// All zones.
static zone_t zones[ZONE_MAX];
// Zones stored.
static int count;
// Open zones, the innermost one last.
static open_t stack[DEPTH_MAX];
// Number of open zones, may be larger than DEPTH_MAX.
static int depth;
// Whether anything is measured.
static bool enabled;
// Clock.
static double (*now)(void) = watch_ms;

void prof_enable(bool on) { enabled = on, count = 0, depth = 0; }

void prof_clock(double (*clock)(void)) {
  now = clock == NULL ? watch_ms : clock;
}

/**
 * @brief Find a zone by its name, or make a new one
 *
 * @param name name
 * @return zone, NULL when all places are taken
 */
static zone_t *find(const char *name) {
  for (int i = 0; i < count; ++i)
    if (zones[i].name == name || strcmp(zones[i].name, name) == 0)
      return &zones[i];
  if (count == ZONE_MAX)
    return NULL;
  return zones[count] = (zone_t){.name = name}, &zones[count++];
}

void prof_begin(const char *name) {
  if (!enabled)
    return;
  if (depth < DEPTH_MAX)
    stack[depth] = (open_t){find(name), now()};
  ++depth;
}

/**
 * @brief Add a visit to its zone and to the zone around it
 *
 * @param at place in the stack
 * @param ms length of the visit
 * @return none
 */
static void add(int at, double ms) {
  zone_t *z = stack[at].zone;
  if (z != NULL)
    ++z->calls, z->total += ms;
  if (at > 0 && stack[at - 1].zone != NULL)
    stack[at - 1].zone->inner += ms;
}

void prof_end(void) {
  if (!enabled || depth == 0)
    return;
  if (--depth < DEPTH_MAX)
    add(depth, now() - stack[depth].start);
}

void prof_next(const char *name) { prof_end(), prof_begin(name); }

int prof_count(void) { return count; }

zone_t prof_zone(int i) { return zones[i]; }

double prof_own(const zone_t *z) { return z->total - z->inner; }
