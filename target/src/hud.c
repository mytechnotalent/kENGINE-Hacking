/**
 * @file hud.c
 * @brief The weapon view and the status bar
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

#include "hud.h"
#include "mods.h"
#include <math.h>

// Seconds each kick picture stays.
#define KICK_TIME 0.07f
// Window height the sizes below are made for.
#define BASE_HEIGHT 720.0f
// Height of the status bar.
#define BAR 72.0f

// Files in the order of weapon_id_t.
static const char *const FILES[WEAPON_COUNT] = {
    "assets/pistol.png", "assets/shotgun.png", "assets/chaingun.png",
    "assets/launcher.png"};
// Colors of the red, blue and yellow key.
static const Color KEYS[3] = {
    {255, 0, 0, 255}, {0, 85, 255, 255}, {255, 255, 0, 255}};
// Weapon sheets.
static Texture2D sheets[WEAPON_COUNT];

bool hud_load(void) {
  bool ok = true;
  for (int i = 0; i < WEAPON_COUNT; ++i)
    sheets[i] = LoadTexture(mods_file(FILES[i])), ok = ok && sheets[i].id != 0;
  return ok;
}

void hud_unload(void) {
  for (int i = 0; i < WEAPON_COUNT; ++i)
    UnloadTexture(sheets[i]);
}

int hud_frame(const player_t *p) {
  float since = WEAPONS[p->weapon].cooldown - p->cooldown;
  int f = 1 + (int)(since / KICK_TIME);
  return p->cooldown <= 0.0f || f > 3 ? 0 : f;
}

/**
 * @brief Window size compared to the size the HUD is made for
 *
 * @param none
 * @return factor, 1 for a window 720 pixels high
 */
static float scale(void) { return (float)GetScreenHeight() / BASE_HEIGHT; }

/**
 * @brief Height of the weapon above the status bar while walking
 *
 * @param walk distance walked, doubled
 * @return offset in picture pixels, negative is up
 */
static float dip_at(float walk) { return fabsf(cosf(walk)) * 8.0f - 232.0f; }

/**
 * @brief Draw the weapon above the status bar
 *
 * @param s simulation
 * @return none
 */
static void draw_weapon(const sim_t *s) {
  float k = scale() * 1.5f, walk = (s->player.pos.x + s->player.pos.y) * 2.0f;
  float x = (float)GetScreenWidth() / 2.0f + (sinf(walk) * 10.0f - 256.0f) * k;
  float y = (float)GetScreenHeight() - BAR * scale(), dip = dip_at(walk);
  Rectangle from = {512.0f * (float)hud_frame(&s->player), 0, 512, 256};
  Rectangle to = {x, y + dip * k, 512.0f * k, 256.0f * k};
  DrawTexturePro(sheets[s->player.weapon], from, to, (Vector2){0}, 0, WHITE);
}

/**
 * @brief Draw a number with a label under it
 *
 * @param at position from the left, 0 to 1
 * @param label label
 * @param value number
 * @param c color of the number
 * @return none
 */
static void draw_value(float at, const char *label, int value, Color c) {
  float k = scale(), y = (float)GetScreenHeight() - BAR * k;
  int x = (int)(at * (float)GetScreenWidth());
  DrawText(TextFormat("%d", value), x, (int)(y + 8 * k), (int)(40 * k), c);
  DrawText(label, x, (int)(y + 50 * k), (int)(16 * k), LIGHTGRAY);
}

/**
 * @brief Draw the keys the player carries
 *
 * @param p player
 * @return none
 */
static void draw_keys(const player_t *p) {
  float k = scale(), y = (float)GetScreenHeight() - (BAR - 14.0f) * k;
  Rectangle r = {(float)GetScreenWidth() * 0.86f, y, 28.0f * k, 40.0f * k};
  for (int i = 0; i < 3; ++i, r.x += 40.0f * k)
    p->keys[i] ? DrawRectangleRec(r, KEYS[i])
               : DrawRectangleLinesEx(r, 2.0f, GRAY);
}

/**
 * @brief Draw the dark strip behind the numbers
 *
 * @param none
 * @return none
 */
static void draw_strip(void) {
  int h = (int)(BAR * scale()), y = GetScreenHeight() - h;
  DrawRectangle(0, y, GetScreenWidth(), h, (Color){20, 20, 24, 255});
}

/**
 * @brief Draw the numbers on the status bar
 *
 * @param s simulation
 * @param w weapon in hand
 * @return none
 */
static void draw_bar(const sim_t *s, const weapon_def_t *w) {
  const player_t *p = &s->player;
  int hp = (int)ceilf(p->health.hp);
  draw_value(0.04f, w->name, p->ammo[w->ammo], GOLD);
  draw_value(0.24f, "health", hp, hp > 25 ? RAYWHITE : RED);
  draw_value(0.44f, "armor", (int)p->health.armor, SKYBLUE);
  draw_value(0.64f, "score", s->tally.score, RAYWHITE);
}

/**
 * @brief Draw the crosshair and the message
 *
 * @param s simulation
 * @return none
 */
static void draw_view(const sim_t *s) {
  int x = GetScreenWidth() / 2, y = GetScreenHeight() / 2;
  int size = (int)(26 * scale()), left = x - MeasureText(s->message, size) / 2;
  DrawRectangle(x - 7, y - 1, 14, 2, Fade(WHITE, 0.7f));
  DrawRectangle(x - 1, y - 7, 2, 14, Fade(WHITE, 0.7f));
  if (s->message_time > 0.0f)
    DrawText(s->message, left, size, size, GOLD);
}

void hud_draw(const sim_t *s) {
  draw_weapon(s);
  draw_strip();
  draw_bar(s, &WEAPONS[s->player.weapon]);
  draw_keys(&s->player);
  draw_view(s);
}
