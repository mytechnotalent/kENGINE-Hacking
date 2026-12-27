/**
 * @file paths.c
 * @brief Finds the assets and the folder of the player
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

#include "paths.h"
#include "raylib.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// System this program was built for. Only one of the three lines is used.
#if defined(_WIN32)
#define OS_HERE OS_WINDOWS
#elif defined(__APPLE__)
#define OS_HERE OS_MACOS
#else
#define OS_HERE OS_LINUX
#endif
// Number of rows in the table of user folders.
#define PLACES 4

/**
 * @brief One way to find the user folder
 */
typedef struct {
  os_t os;              // System it belongs to.
  const char *variable; // Environment variable with a folder.
  const char *rest;     // Way from there to the folder of the program.
} place_t;

// User folders. The first row that fits the system and has a value wins.
static const place_t PLACE[PLACES] = {
    {OS_MACOS, "HOME", "/Library/Application Support/"},
    {OS_LINUX, "XDG_DATA_HOME", "/"},
    {OS_LINUX, "HOME", "/.local/share/"},
    {OS_WINDOWS, "APPDATA", "\\"},
};
// Name of the program, and a file that is there when the assets are there.
static const char *app = "kengine-program", *sign;
// The user folder, empty when there is none.
static char user[PATHS_MAX];

os_t paths_os(void) { return OS_HERE; }

void paths_app(const char *name, const char *proof) {
  app = name, sign = proof;
}

/**
 * @brief Whether a folder name is complete, from the root of the disk on
 *
 * @param os system
 * @param path folder name, NULL when there is none
 * @return true for names such as "/home/ana" or "C:\\Users\\Ana"
 */
static bool absolute(os_t os, const char *path) {
  if (path == NULL || path[0] == '\0')
    return false;
  if (os != OS_WINDOWS)
    return path[0] == '/';
  return path[1] == ':' || strncmp(path, "\\\\", 2) == 0;
}

bool paths_user_folder(os_t os, env_fn env, char *out, size_t size) {
  for (const place_t *p = PLACE; p < PLACE + PLACES; ++p) {
    const char *base = p->os == os ? env(p->variable) : NULL;
    if (absolute(os, base))
      return (size_t)snprintf(out, size, "%s%s%s", base, p->rest, app) < size;
  }
  return false;
}

/**
 * @brief Make a folder the working folder if the assets are in it
 *
 * @param program folder of the program
 * @param rest way from there to the folder to try
 * @return true when the assets were found
 */
static bool enter(const char *program, const char *rest) {
  const char *folder = TextFormat("%s%s", program, rest);
  return FileExists(TextFormat("%s%s", folder, sign)) &&
         ChangeDirectory(folder) == 0;
}

bool paths_begin(os_t os, env_fn env, const char *program) {
  if (!paths_user_folder(os, env, user, sizeof(user)))
    user[0] = '\0';
  return sign == NULL || enter(program, "../Resources/") ||
         enter(program, "") || FileExists(sign);
}

/**
 * @brief Look up an environment variable
 *
 * @param name name
 * @return value, NULL when it is not set
 */
static const char *lookup(const char *name) { return getenv(name); }

bool paths_start(void) {
  return paths_begin(paths_os(), lookup, GetApplicationDirectory());
}

const char *paths_user(const char *name) {
  static char path[PATHS_MAX + 32];
  int n = snprintf(path, sizeof(path), "%s/%s", user, name);
  bool ok = user[0] != '\0' && n < (int)sizeof(path);
  return ok && MakeDirectory(user) == 0 ? path : "";
}

/**
 * @brief Swap two files in three steps, and undo the first if a later one fails
 *
 * @param move renames one file
 * @param from new file
 * @param to name of the old file
 * @return true on success
 */
static bool swap(rename_fn move, const char *from, const char *to) {
  const char *old = TextFormat("%s.old", to);
  remove(old);
  if (move(to, old) != 0)
    return false;
  bool ok = move(from, to) == 0;
  return (ok ? remove(old) : move(old, to)) == 0 && ok;
}

bool paths_replace_with(rename_fn move, const char *from, const char *to) {
  return move(from, to) == 0 || swap(move, from, to);
}

bool paths_replace(const char *from, const char *to) {
  return paths_replace_with(rename, from, to);
}
