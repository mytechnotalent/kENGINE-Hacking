/**
 * @file mods.c
 * @brief Files that replace files of the game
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

#include "mods.h"
#include "manifest.h"
#include "modcheck.h"
#include "raylib.h"
#include "safepath.h"
#include <stdlib.h>
#include <string.h>

// Every file of the game begins with this. Mods leave it out.
#define ASSETS "assets/"

// Folder of all mods and the names of the mods in it.
static char home[SAFE_PATH];
static char names[MODS_MAX][MODS_NAME];
static int count;
// Receives what is refused.
static FILE *notes;

/**
 * @brief Say why something is not used
 *
 * @param mod name of the mod
 * @param file file in it, empty for the mod itself
 * @param why reason
 * @return none
 */
static void refuse(const char *mod, const char *file, const char *why) {
  if (notes != NULL)
    fprintf(notes, "mod %s: %s %s\n", mod, file, why);
}

/**
 * @brief Remember one mod
 *
 * @param name name of its folder
 * @return NULL, or why there is no room for it
 */
static const char *keep(const char *name) {
  if (count == MODS_MAX)
    return "is one too many";
  if (strlen(name) >= MODS_NAME)
    return "has a name that is too long";
  return strcpy(names[count++], name), NULL;
}

/**
 * @brief Take one folder as a mod
 *
 * @param name name of the folder
 * @return none
 */
static void take(const char *name) {
  char path[SAFE_PATH];
  safe_t s = safepath_folder(home, name, path);
  const char *why = s == SAFE_OK ? keep(name) : safepath_text(s);
  if (why != NULL)
    refuse(name, "it", why);
}

/**
 * @brief Order for qsort: by the alphabet
 *
 * @param a first path
 * @param b second path
 * @return negative when a comes first
 */
static int by_name(const void *a, const void *b) {
  return strcmp(*(char *const *)a, *(char *const *)b);
}

/**
 * @brief Look at everything in the folder, in the order of the alphabet
 *
 * @param none
 * @return none
 */
static void take_all(void) {
  FilePathList l = LoadDirectoryFiles(home);
  qsort(l.paths, l.count, sizeof(l.paths[0]), by_name);
  for (unsigned i = 0; i < l.count; ++i)
    if (GetFileName(l.paths[i])[0] != '.')
      take(GetFileName(l.paths[i]));
  UnloadDirectoryFiles(l);
}

int mods_open(const char *folder, FILE *log) {
  mods_close(), notes = log;
  snprintf(home, sizeof(home), "%s", folder);
  if (DirectoryExists(home))
    take_all();
  return count;
}

void mods_close(void) { count = 0, home[0] = '\0'; }

int mods_count(void) { return count; }

const char *mods_name(int i) { return names[i]; }

/**
 * @brief Find a file in one mod
 *
 * @param mod name of the mod
 * @param name name of the file in it
 * @param out receives the file, SAFE_PATH bytes
 * @return SAFE_OK, or why it cannot be used
 */
static safe_t find(const char *mod, const char *name, char *out) {
  char root[SAFE_PATH];
  safe_t s = safepath_folder(home, mod, root);
  return s == SAFE_OK ? safepath_file(root, name, out) : s;
}

/**
 * @brief Look for a file in one mod and check it
 *
 * @param mod name of the mod
 * @param asset file of the game
 * @param out receives the file of the mod, SAFE_PATH bytes
 * @return true when it is there and fits
 */
static bool offer(const char *mod, const char *asset, char *out) {
  const char *name = asset + strlen(ASSETS), *why = NULL;
  safe_t s = find(mod, name, out);
  if (s != SAFE_MISSING)
    why = s == SAFE_OK ? modcheck_problem(asset, out) : safepath_text(s);
  why != NULL ? refuse(mod, name, why) : (void)0;
  return s == SAFE_OK && why == NULL;
}

const char *mods_file(const char *asset) {
  static char path[SAFE_PATH];
  bool ours = strncmp(asset, ASSETS, strlen(ASSETS)) == 0;
  for (int i = 0; ours && i < count; ++i)
    if (offer(names[i], asset, path))
      return path;
  return asset;
}

/**
 * @brief Print one file when a mod replaces it
 *
 * @param asset file of the game
 * @param out receives the line
 * @return 1 when it is replaced, 0 otherwise
 */
static int print_file(const char *asset, FILE *out) {
  const char *file = mods_file(asset);
  if (file == asset)
    return 0;
  return fprintf(out, "%s <- %s\n", asset, file + strlen(home) + 1), 1;
}

/**
 * @brief Print the names of all mods
 *
 * @param out receives the lines
 * @return none
 */
static void print_mods(FILE *out) {
  for (int i = 0; i < count; ++i)
    fprintf(out, "mod %d: %s\n", i + 1, names[i]);
}

int mods_report(FILE *out) {
  static manifest_t m;
  int n = 0, files = manifest_load(&m, MANIFEST_FILE) ? m.count : 0;
  print_mods(out);
  for (int i = 0; i < files; ++i)
    n += print_file(m.list[i].path, out);
  return fprintf(out, "replaced: %d of %d files\n", n, files), n;
}
