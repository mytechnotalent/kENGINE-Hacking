/**
 * @file meter.c
 * @brief Measures the running game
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

#include "meter.h"
#include "frametime.h"
#include "goals.h"
#include "laps.h"
#include "memuse.h"
#include "panel.h"
#include "prof.h"
#include "raylib.h"
#include "stopwatch.h"

// Rate the budget is made for, in frames per second.
#define RATE 60

// Frame times of the last seconds.
static frametime_t frames;
// Parts of the current frame.
static budget_t budget;
// Work of the last frames.
static frametime_t work;
// Parts of the last loading.
static laps_t loading;
// True while the panel is shown.
static bool shown;

void meter_frame(float ms) {
  frametime_add(&frames, ms), frametime_add(&work, budget_work(&budget));
  budget_start(&budget, watch_ms());
}

void meter_part(part_t p) { budget_end(&budget, p, watch_ms()); }

void meter_load(void) { laps_start(&loading, watch_ms()); }

void meter_loaded(const char *name) {
  float ms = laps_mark(&loading, name, watch_ms());
  TraceLog(LOG_INFO, "LOAD: %s %.1f ms", name, ms);
}

void meter_toggle(void) { shown = !shown, prof_enable(shown); }

/**
 * @brief Write the frame times
 *
 * @param none
 * @return none
 */
static void draw_pace(void) {
  pace_t p = frametime_pace(&frames);
  panel_line(TextFormat("frame %.1f ms, %.0f per second", p.average,
                        pace_rate(p.average)));
  panel_line(TextFormat("slow %.1f ms, worst %.1f ms", p.slow, p.worst));
}

/**
 * @brief Write how much of the budget the work needs
 *
 * @param none
 * @return none
 */
static void draw_budget(void) {
  pace_t p = frametime_pace(&work);
  panel_line(TextFormat("work %.2f ms, %.0f%% of %.1f ms", p.average,
                        budget_share(p.average, RATE), budget_limit(RATE)));
  bool ok = goal_met(GOAL_WORK, p.slow) && goal_met(GOAL_JERK, p.worst);
  panel_line(TextFormat("slow work %.2f ms, worst %.2f ms%s", p.slow, p.worst,
                        ok ? "" : ", TOO SLOW"));
}

/**
 * @brief Write the memory
 *
 * @param none
 * @return none
 */
static void draw_memory(void) {
  panel_line(TextFormat("memory %.1f MB at most", memuse_mb(memuse_peak())));
}

/**
 * @brief Write the parts of the last loading
 *
 * @param none
 * @return none
 */
static void draw_loading(void) {
  for (int i = 0; i < loading.count; ++i)
    panel_line(TextFormat("load %s %.1f ms", loading.name[i], loading.ms[i]));
}

/**
 * @brief Write the zones of the profiler
 *
 * @param none
 * @return none
 */
static void draw_zones(void) {
  for (int i = 0; i < prof_count(); ++i) {
    zone_t z = prof_zone(i);
    float ms = z.calls > 0 ? (float)(prof_own(&z) / z.calls) : 0.0f;
    panel_line(TextFormat("%s %.4f ms", z.name, ms));
  }
}

void meter_draw(void) {
  if (!shown)
    return;
  panel_begin(), draw_pace(), draw_budget();
  draw_memory(), draw_loading(), draw_zones();
}
