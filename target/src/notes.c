/**
 * @file notes.c
 * @brief Release notes from a file of changes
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

#include "notes.h"
#include "textfile.h"
#include <string.h>

// Most lines in a changes file.
#define LINES_MAX 512

// Beginnings of the lines and headings of the notes, by note_kind_t.
static const char *const WORDS[NOTE_KINDS] = {"new: ", "changed: ", "fixed: "};
static const char *const HEADINGS[NOTE_KINDS] = {"New", "Changed", "Fixed"};
// Lines of the file.
static char *lines[LINES_MAX];

/**
 * @brief Text after a word at the beginning of a line
 *
 * @param line line
 * @param word word
 * @return rest of the line, NULL when it begins with something else
 */
static const char *after(const char *line, const char *word) {
  size_t n = strlen(word);
  return strncmp(line, word, n) == 0 ? line + n : NULL;
}

/**
 * @brief Store a version
 *
 * @param n notes
 * @param line line of the file
 * @return true when the line names a version
 */
static bool read_version(notes_t *n, const char *line) {
  const char *text = after(line, "version ");
  if (text == NULL || n->version_count >= VERSIONS_MAX)
    return false;
  n->versions[n->version_count++] = text;
  return true;
}

/**
 * @brief Kind of change that a line begins with
 *
 * @param line line of the file
 * @return note_kind_t, NOTE_KINDS when it is no change
 */
static int kind_of(const char *line) {
  int k = 0;
  while (k < NOTE_KINDS && after(line, WORDS[k]) == NULL)
    ++k;
  return k;
}

/**
 * @brief Store a change of the version read last
 *
 * @param n notes
 * @param line line of the file
 * @return true when the line is a change and has a version above it
 */
static bool read_note(notes_t *n, const char *line) {
  int k = kind_of(line), version = n->version_count - 1;
  if (k == NOTE_KINDS || version < 0 || n->count >= NOTES_MAX)
    return false;
  const char *text = after(line, WORDS[k]);
  n->notes[n->count++] = (note_t){version, (note_kind_t)k, text};
  return true;
}

/**
 * @brief Read one line
 *
 * @param n notes
 * @param line line without spaces at its ends
 * @return false when it makes no sense
 */
static bool read_line(notes_t *n, const char *line) {
  return line[0] == '\0' || line[0] == '#' || read_version(n, line) ||
         read_note(n, line);
}

/**
 * @brief Read every line of the text in memory
 *
 * @param n notes
 * @return number of the first line that makes no sense, 0 when all are fine
 */
static int read_all(notes_t *n) {
  int count = text_lines(n->bytes, lines, LINES_MAX);
  for (int i = 0; i < count; ++i)
    if (!read_line(n, lines[i]))
      return i + 1;
  return 0;
}

bool notes_load(notes_t *n, const char *path) {
  n->version_count = n->count = n->bad_line = 0;
  if (file_read(path, n->bytes, NOTES_BYTES) < 0)
    return false;
  n->bad_line = read_all(n);
  return n->bad_line == 0 && n->count > 0;
}

/**
 * @brief Write one change, with a heading above the first one
 *
 * @param t change
 * @param first true for the first change of its kind
 * @param f open file
 * @return none
 */
static void print_note(const note_t *t, bool first, FILE *f) {
  if (first)
    fprintf(f, "\n### %s\n\n", HEADINGS[t->kind]);
  fprintf(f, "- %s\n", t->text);
}

/**
 * @brief Write the changes of one kind in one version
 *
 * @param n notes
 * @param version index of the version
 * @param kind kind
 * @param f open file
 * @return none
 */
static void print_kind(const notes_t *n, int version, int kind, FILE *f) {
  int written = 0;
  for (const note_t *t = n->notes; t < n->notes + n->count; ++t)
    if (t->version == version && (int)t->kind == kind)
      print_note(t, written++ == 0, f);
}

void notes_print(const notes_t *n, FILE *f) {
  fprintf(f, "# kENGINE release notes\n");
  for (int v = 0; v < n->version_count; ++v) {
    fprintf(f, "\n## Version %s\n", n->versions[v]);
    for (int k = 0; k < NOTE_KINDS; ++k)
      print_kind(n, v, k, f);
  }
}
