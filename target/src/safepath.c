/**
 * @file safepath.c
 * @brief Names that stay inside a folder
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

#ifndef _POSIX_C_SOURCE
#define _POSIX_C_SOURCE 200809L
#endif
#include "safepath.h"
#include <ctype.h>
#include <stdio.h>
#include <string.h>
#ifdef _WIN32
#include <windows.h>
#else
#include <sys/stat.h>
#endif

/**
 * @brief What the disk has under a name
 */
typedef enum {
  FOUND_NOTHING, // No such name.
  FOUND_FILE,    // A normal file with one name.
  FOUND_FOLDER,  // A folder.
  FOUND_LINK,    // A link, or a file with a second name elsewhere.
} found_t;

// Words by safe_t.
static const char *const TEXT[] = {"is fine", "is missing",
                                   "has a name that is not allowed",
                                   "is a link", "is not the right kind"};

/**
 * @brief Whether a letter may stand in a name
 *
 * @param c letter
 * @return true for letters, digits, '_', '-', '.' and '/'
 */
static bool plain(char c) {
  return c != '\0' && (isalnum((unsigned char)c) || strchr("_-./", c) != NULL);
}

/**
 * @brief Whether a letter may follow another one
 *
 * @param before letter before it, '/' at the start of a name
 * @param c letter
 * @return false for an empty part and for a part that begins with a dot
 */
static bool follows(char before, char c) {
  return plain(c) && (before != '/' || (c != '/' && c != '.'));
}

bool safepath_name(const char *name) {
  size_t n = strlen(name);
  bool ok = n > 0 && n < SAFE_NAME && name[n - 1] != '/';
  for (size_t i = 0; ok && i < n; ++i)
    ok = follows(i == 0 ? '/' : name[i - 1], name[i]);
  return ok;
}

#ifdef _WIN32
/**
 * @brief Ask Windows about a name without following a link
 *
 * @param path full name
 * @return what is there
 */
static found_t look(const char *path) {
  DWORD a = GetFileAttributesA(path);
  if (a == INVALID_FILE_ATTRIBUTES)
    return FOUND_NOTHING;
  if (a & FILE_ATTRIBUTE_REPARSE_POINT)
    return FOUND_LINK;
  return a & FILE_ATTRIBUTE_DIRECTORY ? FOUND_FOLDER : FOUND_FILE;
}
#else
/**
 * @brief Ask the disk about a name without following a link
 *
 * @param path full name
 * @return what is there
 */
static found_t look(const char *path) {
  struct stat st;
  if (lstat(path, &st) != 0)
    return FOUND_NOTHING;
  if (S_ISDIR(st.st_mode))
    return FOUND_FOLDER;
  return S_ISREG(st.st_mode) && st.st_nlink == 1 ? FOUND_FILE : FOUND_LINK;
}
#endif

/**
 * @brief Compare what is there with what should be there
 *
 * @param have what the disk has
 * @param want FOUND_FILE or FOUND_FOLDER
 * @return result
 */
static safe_t judge(found_t have, found_t want) {
  if (have == FOUND_NOTHING || have == FOUND_LINK)
    return have == FOUND_LINK ? SAFE_LINK : SAFE_MISSING;
  return have == want ? SAFE_OK : SAFE_KIND;
}

/**
 * @brief Look at every folder on the way and at the end
 *
 * @param path full name, cut at each slash for a moment
 * @param from where the name inside the root begins
 * @param want FOUND_FILE or FOUND_FOLDER
 * @return first problem, or SAFE_OK
 */
static safe_t walk(char *path, size_t from, found_t want) {
  safe_t s = SAFE_OK;
  char *cut = strchr(path + from, '/');
  for (; s == SAFE_OK && cut != NULL; cut = strchr(cut + 1, '/'))
    *cut = '\0', s = judge(look(path), FOUND_FOLDER), *cut = '/';
  return s == SAFE_OK ? judge(look(path), want) : s;
}

/**
 * @brief Find a file or a folder
 *
 * @param root folder that must not be left
 * @param name name inside of it
 * @param out receives the full name
 * @param want FOUND_FILE or FOUND_FOLDER
 * @return result
 */
static safe_t find(const char *root, const char *name, char *out,
                   found_t want) {
  int n = snprintf(out, SAFE_PATH, "%s/%s", root, name);
  bool ok = root[0] != '\0' && safepath_name(name) && n < SAFE_PATH;
  safe_t s = ok ? walk(out, strlen(root) + 1, want) : SAFE_BAD;
  out[0] = s == SAFE_OK ? out[0] : '\0';
  return s;
}

safe_t safepath_file(const char *root, const char *name, char *out) {
  return find(root, name, out, FOUND_FILE);
}

safe_t safepath_folder(const char *root, const char *name, char *out) {
  return find(root, name, out, FOUND_FOLDER);
}

const char *safepath_text(safe_t s) { return TEXT[s]; }
