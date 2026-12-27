/**
 * @file packs.c
 * @brief Campaigns from somebody else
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

#include "packs.h"
#include "raylib.h"
#include "textfile.h"
#include <ctype.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>

// Largest list in bytes, and most lines in it.
#define LIST_MAX 2048
#define LINES_MAX 64
// First line of every list. The number changes when the format changes.
#define MAGIC "kengine-pack 1"
// Longest time a level may ask for, in seconds.
#define PAR_MAX 3600

// All packs.
static pack_t packs[PACKS_MAX];
static int count;
// Text of the list that is being read, with room for one byte too many.
static char text[LIST_MAX + 2];
static char *lines[LINES_MAX];

/**
 * @brief Write down a problem
 *
 * @param p pack
 * @param format text as for printf
 * @param ... values
 * @return false, so that a check can end with it
 */
static bool fail(pack_t *p, const char *format, ...) {
  va_list args;
  va_start(args, format);
  vsnprintf(p->why, sizeof(p->why), format, args);
  va_end(args);
  return false;
}

/**
 * @brief Whether a folder name can be part of the name of a save file
 *
 * Only small letters, because some disks do not tell "Annex" from "annex".
 *
 * @param id name of the folder
 * @return true for small letters, digits, '-' and '_'
 */
static bool good_id(const char *id) {
  size_t n = strspn(id, "abcdefghijklmnopqrstuvwxyz0123456789-_");
  return n > 0 && n < PACK_ID && id[n] == '\0';
}

/**
 * @brief Copy a title when it is short and has only letters we can draw
 *
 * @param to receives the title, PACK_TITLE bytes
 * @param from text from the list
 * @return true when it was copied
 */
static bool copy_title(char *to, const char *from) {
  size_t n = strlen(from);
  bool ok = n > 0 && n < PACK_TITLE;
  for (size_t i = 0; ok && i < n; ++i)
    ok = isprint((unsigned char)from[i]);
  return ok && strcpy(to, from) == to;
}

/**
 * @brief Find a map inside a pack
 *
 * @param folder folder of the pack
 * @param file name of the map
 * @param out receives the full name, SAFE_PATH bytes
 * @return NULL, or what is wrong
 */
static const char *find_map(const char *folder, const char *file, char *out) {
  safe_t s = safepath_file(folder, file, out);
  return s == SAFE_OK ? NULL : TextFormat("level %s", safepath_text(s));
}

/**
 * @brief Store the next level after its line was taken apart
 *
 * @param p pack
 * @param file name of the map inside the pack
 * @param par seconds a good run takes
 * @param title name of the level
 * @return NULL, or what is wrong
 */
static const char *add_level(pack_t *p, const char *file, int par,
                             const char *title) {
  int i = p->campaign.count++;
  p->stages[i] = (stage_t){p->titles[i], p->files[i], par, ""};
  if (par < 1 || par > PAR_MAX || !copy_title(p->titles[i], title))
    return "level has a bad time or title";
  return find_map(p->folder, file, p->files[i]);
}

/**
 * @brief Read "file seconds title"
 *
 * @param p pack
 * @param rest text after the word level
 * @return NULL, or what is wrong
 */
static const char *read_level(pack_t *p, const char *rest) {
  char file[SAFE_NAME];
  int par = 0, at = 0, n = sscanf(rest, "%95s %5d %n", file, &par, &at);
  if (n != 2 || at == 0)
    return "write: level, file, seconds, title";
  return p->campaign.count < PACK_LEVELS ? add_level(p, file, par, rest + at)
                                         : "more than 8 levels";
}

/**
 * @brief Read one line after the first
 *
 * @param p pack
 * @param line line without spaces at its ends
 * @return NULL, or what is wrong
 */
static const char *read_line(pack_t *p, const char *line) {
  if (strncmp(line, "level ", 6) == 0)
    return read_level(p, line + 6);
  if (strncmp(line, "name ", 5) == 0)
    return copy_title(p->name, line + 5) ? NULL : "bad name";
  return line[0] == '\0' || line[0] == '#' ? NULL : "unknown word";
}

/**
 * @brief Read every line of the list
 *
 * @param p pack
 * @return true when all are fine
 */
static bool read_lines(pack_t *p) {
  int n = text_lines(text, lines, LINES_MAX), i = 1;
  bool ok = n > 0 && strcmp(lines[0], MAGIC) == 0;
  const char *why = ok ? NULL : "must be " MAGIC;
  while (why == NULL && i < n)
    why = read_line(p, lines[i++]);
  return why == NULL || fail(p, "line %d: %s", i, why);
}

/**
 * @brief Read a file that must be a text of at most LIST_MAX bytes
 *
 * @param path full name
 * @return false when it is larger, cannot be read or has a zero byte in it
 */
static bool slurp(const char *path) {
  int n = file_read(path, text, sizeof(text));
  return n >= 0 && n <= LIST_MAX && (int)strlen(text) == n;
}

/**
 * @brief Read the list of a pack into the memory
 *
 * @param p pack with its folder
 * @return true when it is a text that is not too large
 */
static bool read_text(pack_t *p) {
  char path[SAFE_PATH];
  safe_t s = safepath_file(p->folder, PACK_FILE, path);
  if (s != SAFE_OK)
    return fail(p, PACK_FILE " %s", safepath_text(s));
  return slurp(path) || fail(p, PACK_FILE " is too large or is no text");
}

/**
 * @brief The list named the pack and at least one level
 *
 * @param p pack
 * @return true when all is well
 */
static bool check_complete(pack_t *p) {
  if (p->name[0] == '\0')
    return fail(p, PACK_FILE " has no line with the name");
  return p->campaign.count > 0 || fail(p, PACK_FILE " has no level");
}

/**
 * @brief Check every map of a pack
 *
 * @param p pack
 * @return true when all can be played
 */
static bool check_maps(pack_t *p) {
  char why[MAPCHECK_TEXT];
  for (int i = 0; i < p->campaign.count; ++i)
    if (!mapcheck_file(p->files[i], why))
      return fail(p, "%s: %s", GetFileName(p->files[i]), why);
  return true;
}

/**
 * @brief Find the folder of a pack
 *
 * @param p pack
 * @param home folder that holds the folder of the pack
 * @param id name of the folder
 * @return true when it is a real folder with a good name
 */
static bool find_folder(pack_t *p, const char *home, const char *id) {
  snprintf(p->id, sizeof(p->id), "%s", id);
  if (!good_id(id))
    return fail(p, "the folder needs a short name in small letters");
  safe_t s = safepath_folder(home, id, p->folder);
  return s == SAFE_OK || fail(p, "the folder %s", safepath_text(s));
}

bool pack_load(pack_t *p, const char *home, const char *id) {
  memset(p, 0, sizeof(*p));
  bool ok = find_folder(p, home, id) && read_text(p) && read_lines(p) &&
            check_complete(p) && check_maps(p);
  p->campaign = (campaign_t){p->id, p->name, p->stages, p->campaign.count};
  return ok;
}

/**
 * @brief Whether an earlier pack has the same name
 *
 * @param id name of the folder
 * @return true when one has
 */
static bool taken(const char *id) {
  for (int i = 0; i < count; ++i)
    if (strcmp(packs[i].id, id) == 0)
      return true;
  return false;
}

/**
 * @brief Add one pack, damaged or not
 *
 * @param home folder that holds the folder of the pack
 * @param id name of the folder
 * @return none
 */
static void add(const char *home, const char *id) {
  if (id[0] == '.' || count == PACKS_MAX)
    return;
  if (pack_load(&packs[count], home, id) && taken(id))
    fail(&packs[count], "another pack has the same name");
  ++count;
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
 * @brief Add every pack in a folder
 *
 * @param home folder that exists
 * @return none
 */
static void add_all(const char *home) {
  FilePathList l = LoadDirectoryFiles(home);
  qsort(l.paths, l.count, sizeof(l.paths[0]), by_name);
  for (unsigned i = 0; i < l.count; ++i)
    add(home, GetFileName(l.paths[i]));
  UnloadDirectoryFiles(l);
}

int packs_open(const char *shipped, const char *user) {
  campaign_use(NULL), count = 0;
  if (DirectoryExists(shipped))
    add_all(shipped);
  if (DirectoryExists(user))
    add_all(user);
  return count;
}

const pack_t *packs_get(int i) {
  return i >= 0 && i < count ? &packs[i] : NULL;
}

const campaign_t *packs_campaign(const char *id) {
  if (id[0] == '\0')
    return campaign_main();
  for (int i = 0; i < count; ++i)
    if (strcmp(packs[i].id, id) == 0 && packs[i].why[0] == '\0')
      return &packs[i].campaign;
  return NULL;
}

/**
 * @brief Print one pack
 *
 * @param p pack
 * @param out receives the lines
 * @return 1 when it cannot be played, 0 otherwise
 */
static int print_pack(const pack_t *p, FILE *out) {
  bool bad = p->why[0] != '\0';
  fprintf(out, "pack %s: %s\n", p->id, bad ? p->why : p->name);
  for (int i = 0; !bad && i < p->campaign.count; ++i)
    fprintf(out, "  %d. %s, %d s\n", i + 1, p->titles[i], p->stages[i].par);
  return bad;
}

int packs_report(FILE *out) {
  int bad = 0;
  for (int i = 0; i < count; ++i)
    bad += print_pack(&packs[i], out);
  return fprintf(out, "packs: %d, cannot be played: %d\n", count, bad), bad;
}
