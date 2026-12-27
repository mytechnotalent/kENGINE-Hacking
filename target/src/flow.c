/**
 * @file flow.c
 * @brief The way through the campaign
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

#include "flow.h"
#include "codec.h"
#include "mods.h"
#include <string.h>

void flow_new(flow_t *f, int skill) {
  memset(f, 0, sizeof(*f));
  f->skill = skill;
}

const char *flow_file(const flow_t *f) {
  const campaign_t *c = campaign_now();
  bool there = f->level >= 0 && f->level < c->count;
  return there ? mods_file(c->stages[f->level].file) : NULL;
}

uint32_t flow_map_sum(const flow_t *f) {
  const char *path = flow_file(f);
  int size = 0;
  unsigned char *data = path ? LoadFileData(path, &size) : NULL;
  uint32_t sum = data ? codec_crc(data, (size_t)size) : 0;
  return UnloadFileData(data), sum;
}

bool flow_enter(const flow_t *f, sim_t *s) {
  const char *path = flow_file(f);
  if (path == NULL || !sim_load(s, path, f->skill))
    return false;
  if (f->carrying)
    sim_carry(s, &f->carry);
  return true;
}

/**
 * @brief Add the counters of one level to the totals
 *
 * @param t totals
 * @param l counters of the level
 * @return none
 */
static void add(tally_t *t, const tally_t *l) {
  t->kills += l->kills, t->enemies += l->enemies;
  t->items += l->items, t->item_total += l->item_total;
  t->secrets += l->secrets, t->secret_total += l->secret_total;
  t->score += l->score;
}

bool flow_finish(flow_t *f, const sim_t *s) {
  add(&f->total, &s->tally);
  f->ticks += s->tick;
  f->carry = s->player, f->carrying = true;
  return ++f->level < campaign_now()->count;
}
