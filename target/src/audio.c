/**
 * @file audio.c
 * @brief Sounds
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

#include "audio.h"
#include "mods.h"
#include "raylib.h"

// Number of sounds: four weapons, ten events and the menu click.
#define SOUNDS 15
// First sound that belongs to an event.
#define FIRST_EVENT 4
// Sound of the menu.
#define CLICK 14

// Files. From FIRST_EVENT on, in the order of the event_t bits after EV_SHOT.
static const char *const FILES[SOUNDS] = {
    "assets/sfx/pistol.ogg",   "assets/sfx/shotgun.ogg",
    "assets/sfx/chaingun.ogg", "assets/sfx/launcher.ogg",
    "assets/sfx/empty.ogg",    "assets/sfx/hit.ogg",
    "assets/sfx/kill.ogg",     "assets/sfx/hurt.ogg",
    "assets/sfx/pickup.ogg",   "assets/sfx/door.ogg",
    "assets/sfx/denied.ogg",   "assets/sfx/boom.ogg",
    "assets/sfx/secret.ogg",   "assets/sfx/teleport.ogg",
    "assets/sfx/click.ogg"};
// Loaded sounds.
static Sound sounds[SOUNDS];

bool audio_load(void) {
  bool ok = true;
  InitAudioDevice();
  for (int i = 0; i < SOUNDS; ++i)
    sounds[i] = LoadSound(mods_file(FILES[i])),
    ok = ok && IsSoundValid(sounds[i]);
  return ok;
}

void audio_unload(void) {
  for (int i = 0; i < SOUNDS; ++i)
    UnloadSound(sounds[i]);
  CloseAudioDevice();
}

void audio_volume(int volume) {
  for (int i = 0; i < SOUNDS; ++i)
    SetSoundVolume(sounds[i], (float)volume / 10.0f);
}

void audio_events(unsigned events, int weapon) {
  if (events & 1u)
    PlaySound(sounds[weapon]);
  for (int i = FIRST_EVENT; i < CLICK; ++i)
    if (events >> (i - FIRST_EVENT + 1) & 1u)
      PlaySound(sounds[i]);
}

void audio_click(void) { PlaySound(sounds[CLICK]); }
