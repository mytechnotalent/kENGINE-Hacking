/**
 * @file apidoc.c
 * @brief Reads the comments of header files and writes a reference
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

#include "apidoc.h"
#include <ctype.h>
#include <string.h>

/**
 * @brief Add letters to a text as long as there is room
 *
 * @param out text, APIDOC_TEXT characters
 * @param from first letter
 * @param n number of letters
 * @return none
 */
static void add(char *out, const char *from, size_t n) {
  size_t used = strlen(out), room = APIDOC_TEXT - 1 - used;
  n = n < room ? n : room;
  memcpy(out + used, from, n), out[used + n] = '\0';
}

/**
 * @brief Find the end of a line
 *
 * @param p letter in the line
 * @return the line break, or the end of the text
 */
static const char *line_end(const char *p) { return p + strcspn(p, "\n"); }

/**
 * @brief Whether a letter only decorates a comment
 *
 * @param c letter
 * @return true for blanks, stars and slashes
 */
static bool decoration(char c) { return c == ' ' || c == '*' || c == '/'; }

/**
 * @brief Remove stars, slashes and blanks from both ends of a line
 *
 * @param from first letter, moved to the first word
 * @param to letter behind the last one, moved to the end of the last word
 * @return none
 */
static void trim(const char **from, const char **to) {
  while (*from < *to && decoration(**from))
    ++*from;
  while (*from < *to && decoration((*to)[-1]))
    --*to;
}

/**
 * @brief Add one line of a comment, without its stars and slashes
 *
 * The first and the last line of a block have no words and are left out.
 *
 * @param s place
 * @param from first letter of the line
 * @param to letter behind the last one
 * @return none
 */
static void add_line(apidoc_scan_t *s, const char *from, const char *to) {
  bool last = to[-1] == '/';
  trim(&from, &to);
  if (from < to || (s->about[0] && !last))
    add(s->about, from, (size_t)(to - from)), add(s->about, "\n", 1);
}

/**
 * @brief Find the end of the last line of a comment
 *
 * @param p first slash
 * @return the line break, or the end of the text
 */
static const char *comment_end(const char *p) {
  const char *last = strncmp(p, "/*", 2) == 0 ? strstr(p, "*/") : p;
  return last ? line_end(last) : p + strlen(p);
}

/**
 * @brief Read a comment and remember it
 *
 * @param s place at the first slash
 * @return none
 */
static void read_comment(apidoc_scan_t *s) {
  const char *end, *stop = comment_end(s->at);
  for (; s->at < stop; s->at = end + (*end == '\n'))
    end = line_end(s->at), add_line(s, s->at, end);
}

/**
 * @brief Whether a letter may be part of a name
 *
 * @param c letter
 * @return true for letters, digits and _
 */
static bool name_letter(char c) {
  return isalnum((unsigned char)c) || c == '_';
}

/**
 * @brief Copy the name that ends before a place
 *
 * @param from start of the text
 * @param to place, letters that are no name are skipped
 * @param out receives the name, APIDOC_NAME characters
 * @return none
 */
static void name_before(const char *from, const char *to, char *out) {
  while (to > from && !name_letter(to[-1]))
    --to;
  const char *first = to;
  while (first > from && name_letter(first[-1]))
    --first;
  snprintf(out, APIDOC_NAME, "%.*s", (int)(to - first), first);
}

/**
 * @brief Hand over a thing together with the comment that waited for it
 *
 * The line break after the thing is skipped too, so each line break that
 * apidoc_next sees is an empty line.
 *
 * @param s place at the first letter of the thing
 * @param d receives the thing
 * @param n number of its letters
 * @return none
 */
static void take(apidoc_scan_t *s, apidoc_t *d, size_t n) {
  d->code[0] = d->about[0] = '\0';
  add(d->code, s->at, n);
  add(d->about, s->about, strlen(s->about));
  s->at += n, s->at += *s->at == '\n';
}

/**
 * @brief Find the end of a macro, which may have several lines
 *
 * @param p first letter
 * @return the line break, or the end of the text
 */
static const char *macro_end(const char *p) {
  const char *end = line_end(p);
  while (*end && end > p && end[-1] == '\\')
    end = line_end(end + 1);
  return end;
}

/**
 * @brief Read a line that begins with #
 *
 * @param s place
 * @param d receives the macro
 * @return false for #include and others, and for a macro without a value
 */
static bool read_macro(apidoc_scan_t *s, apidoc_t *d) {
  int n = 0;
  take(s, d, (size_t)(macro_end(s->at) - s->at)), d->kind = APIDOC_MACRO;
  return sscanf(d->code, "#define %63[A-Za-z0-9_]%n", d->name, &n) == 1 &&
         d->code[n] != '\0';
}

/**
 * @brief Find the semicolon that ends a declaration
 *
 * @param p first letter
 * @return letter behind it, or the end of the text
 */
static const char *code_end(const char *p) {
  int depth = 0;
  for (; *p && (*p != ';' || depth > 0); ++p)
    depth += (*p == '{') - (*p == '}');
  return p + (*p == ';');
}

/**
 * @brief Find the letter behind the name in a declaration
 *
 * @param code declaration
 * @param type true for a type
 * @return place in the declaration
 */
static const char *behind_name(const char *code, bool type) {
  const char *open = strchr(code, '('), *last = code + strlen(code);
  if (open == NULL || (type && strchr(code, '{')))
    return last;
  const char *pointer = type ? strchr(open, ')') : NULL;
  return pointer ? pointer : open;
}

/**
 * @brief Read a function or a type
 *
 * @param s place
 * @param d receives the thing
 * @return true
 */
static bool read_code(apidoc_scan_t *s, apidoc_t *d) {
  take(s, d, (size_t)(code_end(s->at) - s->at)), s->about[0] = '\0';
  bool type = strncmp(d->code, "typedef", 7) == 0;
  d->kind = type ? APIDOC_TYPE : APIDOC_FUNCTION;
  return name_before(d->code, behind_name(d->code, type), d->name), true;
}

/**
 * @brief Read what begins at the start of a line
 *
 * @param s place
 * @param d receives the thing
 * @return true for a thing, false for a comment or an empty line
 */
static bool read_any(apidoc_scan_t *s, apidoc_t *d) {
  if (*s->at == '\n')
    return ++s->at, s->about[0] = '\0', false;
  if (*s->at == '/')
    return read_comment(s), false;
  return *s->at == '#' ? read_macro(s, d) : read_code(s, d);
}

bool apidoc_next(apidoc_scan_t *s, apidoc_t *d) {
  bool found = false;
  while (*s->at && !found)
    found = read_any(s, d);
  return found;
}

/**
 * @brief Find the next line of a comment that begins with a word
 *
 * @param p place in the comment
 * @param word word such as "@param "
 * @return letter behind the word, NULL when there is no such line
 */
static const char *find_line(const char *p, const char *word) {
  for (; *p; p = line_end(p), p += *p == '\n')
    if (strncmp(p, word, strlen(word)) == 0)
      return p + strlen(word);
  return NULL;
}

/**
 * @brief Find the end of a parameter
 *
 * @param p first letter
 * @return the comma or the closing bracket behind it, or the end
 */
static const char *param_end(const char *p) {
  int depth = 0;
  for (; *p && (depth > 0 || (*p != ',' && *p != ')')); ++p)
    depth += (*p == '(') - (*p == ')');
  return p;
}

/**
 * @brief Name of the next parameter
 *
 * The name of "double (*clock)(void)" stands before the first bracket that
 * closes, and that of "int out[2]" before the square one.
 *
 * @param from first letter
 * @param to letter behind the last one
 * @param out receives the name, "none" for void
 * @return none
 */
static void param_name(const char *from, const char *to, char *out) {
  size_t n = strcspn(from, ")[");
  name_before(from, from + n < to ? from + n : to, out);
  if (strcmp(out, "void") == 0)
    snprintf(out, APIDOC_NAME, "none");
}

/**
 * @brief Write a complaint
 *
 * @param why receives the complaint
 * @param d thing it is about
 * @param text what is wrong
 * @param name more text
 * @return false
 */
static bool complain(char *why, const apidoc_t *d, const char *text,
                     const char *name) {
  snprintf(why, APIDOC_WHY, "%s: %s%s", d->name, text, name);
  return false;
}

/**
 * @brief Find the next line about a parameter when it names a certain parameter
 *
 * @param line place in the comment
 * @param real name of the parameter
 * @return the name in the line, NULL when the line is about another one
 */
static const char *same_param(const char *line, const char *real) {
  char told[APIDOC_NAME] = "";
  line = find_line(line, "@param ");
  if (line)
    sscanf(line, "%63s", told);
  return strcmp(real, told) == 0 ? line : NULL;
}

/**
 * @brief Compare the comment with the parameters, one after the other
 *
 * @param d function
 * @param real receives the name of the last parameter that was looked at
 * @return place behind the last line of them, NULL when one is missing
 */
static const char *match_params(const apidoc_t *d, char *real) {
  const char *p = strchr(d->code, '('), *line = d->about, *end;
  for (real[0] = '\0'; line && p && *p && *p != ')'; p = end) {
    end = param_end(p + 1), param_name(p + 1, end, real);
    line = same_param(line, real);
  }
  return line;
}

/**
 * @brief Whether a function has a line for its result and each parameter
 *
 * @param d function
 * @param why receives the complaint
 * @return true when nothing is missing, and nothing is too much
 */
static bool check_function(const apidoc_t *d, char *why) {
  char real[APIDOC_NAME];
  const char *line = match_params(d, real);
  if (!line || find_line(line, "@param "))
    return complain(why, d, line ? "too many @param" : "no @param for ",
                    line ? "" : real);
  return find_line(d->about, "@return ") || complain(why, d, "no @return", "");
}

bool apidoc_check(const apidoc_t *d, char *why) {
  if (d->about[0] == '\0')
    return complain(why, d, "no comment", "");
  if (d->kind != APIDOC_MACRO && !find_line(d->about, "@brief "))
    return complain(why, d, "no @brief", "");
  return d->kind != APIDOC_FUNCTION || check_function(d, why);
}

/**
 * @brief Write one line of a comment as Markdown
 *
 * @param line first letter
 * @param n number of letters
 * @param f open file
 * @return none
 */
static void write_line(const char *line, int n, FILE *f) {
  bool param = strncmp(line, "@param ", 7) == 0;
  int skip = param ? 7 : *line == '@' ? 1 : 0;
  int name = param ? (int)strcspn(line + skip, " \n") : 0;
  line += skip, n -= skip + name;
  fprintf(f, param ? "- `%.*s`:" : skip ? "- %.*s" : "%.*s", name, line);
  fprintf(f, "%.*s\n", n, line + name);
}

/**
 * @brief Write a comment as Markdown
 *
 * @param p the comment
 * @param f open file
 * @return none
 */
static void write_about(const char *p, FILE *f) {
  const char *end;
  p += strncmp(p, "@brief ", 7) == 0 ? 7 : 0;
  for (; *p; p = end + (*end == '\n'))
    end = line_end(p), write_line(p, (int)(end - p), f);
}

void apidoc_write(const apidoc_t *d, FILE *f) {
  fprintf(f, "### `%s`\n\n", d->name), write_about(d->about, f);
  fprintf(f, "\n```c\n%s\n```\n\n", d->code);
}

/**
 * @brief Write the title of a chapter
 *
 * @param name name of the header
 * @param text its text
 * @param f open file
 * @return none
 */
static void write_title(const char *name, const char *text, FILE *f) {
  const char *brief = strstr(text, "@brief ");
  brief = brief ? brief + strlen("@brief ") : "";
  fprintf(f, "## %s\n\n%.*s\n\n", name, (int)(line_end(brief) - brief), brief);
}

/**
 * @brief Write one thing, and complain when its comment is not complete
 *
 * @param d thing
 * @param name name of the header
 * @param f open file for the chapter
 * @param log open file for complaints
 * @return number of complaints, 0 or 1
 */
static int write_thing(const apidoc_t *d, const char *name, FILE *f,
                       FILE *log) {
  char why[APIDOC_WHY];
  bool ok = apidoc_check(d, why);
  apidoc_write(d, f);
  return ok ? 0 : (fprintf(log, "%s: %s\n", name, why), 1);
}

// Thing that is being written, too large to live on the stack of a function.
static apidoc_t now;

int apidoc_header(const char *name, const char *text, FILE *f, FILE *log,
                  int *count) {
  apidoc_scan_t s = {.at = text};
  int bad = 0;
  for (write_title(name, text, f); apidoc_next(&s, &now); ++count[now.kind])
    bad += write_thing(&now, name, f, log);
  return bad;
}
