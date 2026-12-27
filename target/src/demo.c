/**
 * @file demo.c
 * @brief Recorded levels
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

#include "demo.h"
#include "packs.h"
#include "savegame.h"
#include "version.h"
#include <stdio.h>
#include <string.h>

// Bits of a step: 0 to 3 say which numbers have changed.
#define FIRE 16
#define USE 32
#define WEAPON_SHIFT 6

// Texts by demo_state_t.
static const char *const TEXTS[] = {
    [DEMO_OK] = "The demo is good",
    [DEMO_MISSING] = "There is no demo yet",
    [DEMO_DAMAGED] = "The demo is damaged",
    [DEMO_OLD] = "The demo has another format",
    [DEMO_GAME] = "The demo is from another version of the game",
    [DEMO_LEVEL] = "The level of the demo is not installed",
    [DEMO_MAP] = "The map of the demo was changed"};

const char *demo_text(demo_state_t s) { return TEXTS[s]; }

/**
 * @brief The four numbers of a command, to go through them in a loop
 *
 * @param c command
 * @param out receives their places
 * @return none
 */
static void numbers(cmd_t *c, float *out[4]) {
  out[0] = &c->forward, out[1] = &c->strafe;
  out[2] = &c->turn, out[3] = &c->tilt;
}

/**
 * @brief Pack the buttons, and which numbers have changed, into 16 bits
 *
 * The bytes are compared, not the values: 0 and -0 are equal numbers, and yet
 * they are not the same bits.
 *
 * @param now command
 * @param last command before
 * @return bits
 */
static uint16_t to_bits(cmd_t *now, cmd_t *last) {
  float *a[4], *b[4];
  int bits = now->weapon << WEAPON_SHIFT;
  numbers(now, a), numbers(last, b);
  for (int i = 0; i < 4; ++i)
    bits |= (memcmp(a[i], b[i], sizeof(float)) != 0) << i;
  return (uint16_t)(bits | (now->fire ? FIRE : 0) | (now->use ? USE : 0));
}

/**
 * @brief A command with the buttons of 16 bits and the numbers from before
 *
 * @param bits bits of a step
 * @param last command before
 * @return command
 */
static cmd_t from_bits(uint16_t bits, const cmd_t *last) {
  cmd_t c = *last;
  c.fire = (bits & FIRE) != 0, c.use = (bits & USE) != 0;
  c.weapon = bits >> WEAPON_SHIFT;
  return c;
}

/**
 * @brief Transfer the numbers of a command that have changed
 *
 * @param c codec
 * @param now command
 * @param bits bits of the step
 * @return none
 */
static void io_numbers(codec_t *c, cmd_t *now, uint16_t bits) {
  float *a[4];
  numbers(now, a);
  for (int i = 0; i < 4; ++i)
    if (bits >> i & 1)
      codec_float(c, a[i]);
}

/**
 * @brief Transfer one command
 *
 * @param c codec
 * @param now command, stored or replaced
 * @param last command before, replaced by this one
 * @return none
 */
static void io_command(codec_t *c, cmd_t *now, cmd_t *last) {
  uint16_t bits = c->writing ? to_bits(now, last) : 0;
  codec_u16(c, &bits);
  if (!c->writing)
    *now = from_bits(bits, last);
  io_numbers(c, now, bits), *last = *now;
}

void demo_rewind(demo_t *d) { d->pos = 0, d->step = 0, d->last = (cmd_t){0}; }

/**
 * @brief Note where a level comes from
 *
 * @param h head
 * @param f run at the beginning of the level
 * @return none
 */
static void sign(demo_head_t *h, const flow_t *f) {
  snprintf(h->game, DEMO_NAME, "%s", VERSION_TEXT);
  snprintf(h->campaign, DEMO_NAME, "%s", campaign_now()->id);
  h->map = flow_map_sum(f), h->level = f->level, h->skill = f->skill;
}

void demo_start(demo_t *d, const flow_t *f) {
  memset(&d->head, 0, sizeof(d->head));
  demo_rewind(d), d->size = 0, sign(&d->head, f);
  d->head.carrying = f->carrying;
  if (f->carrying)
    d->head.carry = f->carry;
}

bool demo_add(demo_t *d, const cmd_t *c) {
  codec_t to = {d->data, DEMO_BYTES, d->pos, true, d->step < DEMO_STEPS};
  cmd_t copy = *c;
  io_command(&to, &copy, &d->last);
  d->pos = d->size = to.pos, d->step = d->head.steps = d->step + 1;
  return to.ok;
}

bool demo_next(demo_t *d, cmd_t *c) {
  codec_t from = {d->data, d->size, d->pos, false, d->step < d->head.steps};
  if (from.ok)
    io_command(&from, c, &d->last);
  d->pos = from.pos, d->step += from.ok;
  return from.ok;
}

/**
 * @brief Load the level of a demo from the campaign that is chosen now
 *
 * @param h beginning and end of the level
 * @param f run, replaced
 * @param s simulation, replaced
 * @return DEMO_OK, or why it cannot be shown
 */
static demo_state_t enter(const demo_head_t *h, flow_t *f, sim_t *s) {
  *f = (flow_t){.level = h->level, .skill = h->skill};
  f->carrying = h->carrying, f->carry = h->carry;
  if (flow_file(f) != NULL && flow_map_sum(f) != h->map)
    return DEMO_MAP;
  return flow_enter(f, s) ? DEMO_OK : DEMO_LEVEL;
}

demo_state_t demo_enter(demo_t *d, flow_t *f, sim_t *s) {
  const campaign_t *old = campaign_now(), *c = packs_campaign(d->head.campaign);
  if (strcmp(d->head.game, VERSION_TEXT) != 0)
    return DEMO_GAME;
  demo_rewind(d), campaign_use(c);
  demo_state_t state = c != NULL ? enter(&d->head, f, s) : DEMO_LEVEL;
  return campaign_use(state == DEMO_OK ? c : old), state;
}

bool demo_same(const demo_t *d, const sim_t *s) {
  return d->step == d->head.steps && d->head.end == save_sum(s);
}
