/**
 * @file sectors.c
 * @brief The sector height model
 * @author Kevin Thomas
 * @date 2026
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
 * FROM, CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS
 * IN THE SOFTWARE.
 */

#include "sectors.h"
#include <math.h>

int sector_id(const sectormap_t *m, int x, int y) {
  if (x < 0 || y < 0 || x >= m->width || y >= m->height)
    return 0;
  return m->cells[y * m->width + x];
}

sector_t sector_get(const sectormap_t *m, int id) {
  if (id <= 0 || id >= m->count)
    return (sector_t){0, 0};
  return m->defs[id];
}

/**
 * @brief An empty span
 *
 * @param none
 * @return span
 */
static span_t none(void) { return (span_t){0, 0, SPAN_NONE}; }

/**
 * @brief A span between two heights, ordered
 *
 * @param a first height
 * @param b second height
 * @param kind span kind
 * @return span
 */
static span_t between(float a, float b, span_kind_t kind) {
  return (span_t){fminf(a, b), fmaxf(a, b), kind};
}

/**
 * @brief The full wall against a solid neighbor
 *
 * @param a the open sector
 * @return span
 */
static span_t solid_span(sector_t a) {
  return (span_t){a.floor, a.ceil, SPAN_WALL};
}

span_t sector_lower(const sectormap_t *m, int x, int y, int dx, int dy) {
  sector_t a = sector_get(m, sector_id(m, x, y));
  int b = sector_id(m, x + dx, y + dy);
  if (b == 0)
    return solid_span(a);
  sector_t n = sector_get(m, b);
  return n.floor == a.floor ? none() : between(a.floor, n.floor, SPAN_FLOOR);
}

span_t sector_upper(const sectormap_t *m, int x, int y, int dx, int dy) {
  sector_t a = sector_get(m, sector_id(m, x, y));
  int b = sector_id(m, x + dx, y + dy);
  if (b == 0)
    return none();
  sector_t n = sector_get(m, b);
  return n.ceil == a.ceil ? none() : between(a.ceil, n.ceil, SPAN_CEIL);
}

bool sector_can_enter(const sectormap_t *m, int from, int to, float step,
                      float head) {
  sector_t a = sector_get(m, from), b = sector_get(m, to);
  float open = fminf(a.ceil, b.ceil) - fmaxf(a.floor, b.floor);
  return to != 0 && b.floor - a.floor <= step && open >= head;
}

float sector_eye(sector_t s, float eye, float gap) {
  return fminf(s.floor + eye, s.ceil - gap);
}

int sector_at(const sectormap_t *m, Vector2 p) {
  return sector_id(m, (int)floorf(p.x), (int)floorf(p.y));
}

Vector2 sector_slide(const sectormap_t *m, Vector2 p, Vector2 move, float step,
                     float head) {
  Vector2 x = {p.x + move.x, p.y};
  p = sector_can_enter(m, sector_at(m, p), sector_at(m, x), step, head) ? x : p;
  Vector2 y = {p.x, p.y + move.y};
  return sector_can_enter(m, sector_at(m, p), sector_at(m, y), step, head) ? y
                                                                           : p;
}
