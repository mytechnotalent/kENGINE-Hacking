/**
 * @file plist.c
 * @brief The text that describes the program to macOS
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

#include "plist.h"
#include "version.h"
#include <string.h>

// Lines before the entries: XML, and the kind of XML.
static const char HEAD[] =
    "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
    "<!DOCTYPE plist PUBLIC \"-//Apple//DTD PLIST 1.0//EN\" "
    "\"http://www.apple.com/DTDs/PropertyList-1.0.dtd\">\n"
    "<plist version=\"1.0\">\n<dict>\n";
// Lines after the entries.
static const char TAIL[] = "</dict>\n</plist>\n";
// The entries.
static const plist_row_t ROWS[] = {
    {"CFBundleName", "kENGINE"},
    {"CFBundleExecutable", "kengine"},
    {"CFBundleIconFile", "kENGINE"},
    {"CFBundleIdentifier", "com.example.kengine"},
    {"CFBundlePackageType", "APPL"},
    {"CFBundleShortVersionString", VERSION_TEXT},
    {"CFBundleVersion", VERSION_TEXT},
};

const plist_row_t *plist_rows(int *count) {
  *count = (int)(sizeof(ROWS) / sizeof(ROWS[0]));
  return ROWS;
}

const char *plist_value(const char *key) {
  int count;
  const plist_row_t *rows = plist_rows(&count);
  for (int i = 0; i < count; ++i)
    if (strcmp(rows[i].key, key) == 0)
      return rows[i].value;
  return "";
}

/**
 * @brief Write one entry as two lines of XML
 *
 * @param out open file
 * @param row entry
 * @return none
 */
static void print_row(FILE *out, const plist_row_t *row) {
  fprintf(out, "  <key>%s</key>\n", row->key);
  fprintf(out, "  <string>%s</string>\n", row->value);
}

void plist_print(FILE *out) {
  int count;
  const plist_row_t *rows = plist_rows(&count);
  fputs(HEAD, out);
  for (int i = 0; i < count; ++i)
    print_row(out, &rows[i]);
  fputs(TAIL, out);
}
