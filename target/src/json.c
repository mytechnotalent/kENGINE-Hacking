/**
 * @file json.c
 * @brief The small JSON parser
 * @author Kevin Thomas
 * @date 2026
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

#include "json.h"
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

// Maximum tokens in one document.
#define JSON_TOKENS 40960
// Deepest nesting of arrays and objects.
#define JSON_DEPTH 64
// Every character a JSON number may contain.
#define NUMBER_CHARS "+-.0123456789eE"

/**
 * @brief Token kinds
 */
typedef enum {
  TOK_EOF,      // End of input.
  TOK_LBRACE,   // {
  TOK_RBRACE,   // }
  TOK_LBRACKET, // [
  TOK_RBRACKET, // ]
  TOK_COLON,    // :
  TOK_COMMA,    // ,
  TOK_STRING,   // "text"
  TOK_NUMBER,   // 1.5
  TOK_TRUE,     // true
  TOK_FALSE,    // false
  TOK_NULL,     // null
} tok_kind_t;

/**
 * @brief One token
 */
typedef struct {
  tok_kind_t kind; // Kind.
  double num;      // Number value.
  const char *str; // String bytes in the source.
  int len;         // String length.
} token_t;

/**
 * @brief Tokenizer state
 */
typedef struct {
  const char *p; // Cursor in the source.
  int count;     // Tokens produced.
} lexer_t;

/**
 * @brief Parser state
 */
typedef struct {
  json_t *doc;         // Output document.
  const token_t *toks; // Tokens.
  int count;           // Token count.
  int pos;             // Cursor.
  int depth;           // Containers open right now.
} parser_t;

// Tokens of the document being parsed (single-threaded).
static token_t tokens[JSON_TOKENS];

/**
 * @brief Append a token
 *
 * @param lx lexer
 * @param kind token kind
 * @return token, or NULL when the array is full
 */
static token_t *push(lexer_t *lx, tok_kind_t kind) {
  if (lx->count >= JSON_TOKENS)
    return NULL;
  token_t *t = &tokens[lx->count++];
  t->kind = kind, t->num = 0.0, t->str = NULL, t->len = 0;
  return t;
}

/**
 * @brief Find the quote that closes a string
 *
 * @param p first byte after the opening quote
 * @return closing quote, or NULL when the string never ends
 */
static const char *string_end(const char *p) {
  while (*p != '\0' && *p != '"')
    p += p[0] == '\\' && p[1] != '\0' ? 2 : 1;
  return *p == '"' ? p : NULL;
}

/**
 * @brief Lex a quoted string as a slice
 *
 * @param lx lexer
 * @return true on success
 */
static bool lex_string(lexer_t *lx) {
  const char *start = ++lx->p, *end = string_end(start);
  token_t *t = end ? push(lx, TOK_STRING) : NULL;
  if (t == NULL)
    return false;
  t->str = start, t->len = (int)(end - start), lx->p = end + 1;
  return true;
}

/**
 * @brief Store a parsed number token
 *
 * @param lx lexer
 * @param v value
 * @param end end of the number in the source
 * @return true on success
 */
static bool number_token(lexer_t *lx, double v, char *end) {
  token_t *t = push(lx, TOK_NUMBER);
  if (t == NULL)
    return false;
  t->num = v, lx->p = end;
  return true;
}

/**
 * @brief Lex a number
 *
 * @param lx lexer
 * @return true on success
 */
static bool lex_number(lexer_t *lx) {
  char *end;
  double v = strtod(lx->p, &end);
  if (end == lx->p || end != lx->p + strspn(lx->p, NUMBER_CHARS))
    return false;
  return number_token(lx, v, end);
}

/**
 * @brief Match a keyword and push its token
 *
 * @param lx lexer
 * @param word keyword
 * @param kind token kind
 * @return true on success
 */
static bool match(lexer_t *lx, const char *word, tok_kind_t kind) {
  size_t n = strlen(word);
  if (strncmp(lx->p, word, n) != 0)
    return false;
  lx->p += n;
  return push(lx, kind) != NULL;
}

/**
 * @brief Lex true, false or null
 *
 * @param lx lexer
 * @return true on success
 */
static bool lex_word(lexer_t *lx) {
  if (*lx->p == 't')
    return match(lx, "true", TOK_TRUE);
  if (*lx->p == 'f')
    return match(lx, "false", TOK_FALSE);
  return match(lx, "null", TOK_NULL);
}

// Punctuation characters and their token kinds, in step.
static const char PUNCT_CHARS[] = "{}[]:,";
static const tok_kind_t PUNCT_KINDS[] = {TOK_LBRACE,   TOK_RBRACE, TOK_LBRACKET,
                                         TOK_RBRACKET, TOK_COLON,  TOK_COMMA};

/**
 * @brief Token for one punctuation character
 *
 * @param c character
 * @return token kind, TOK_EOF when unknown
 */
static tok_kind_t punct_kind(char c) {
  for (int i = 0; i < 6; ++i)
    if (PUNCT_CHARS[i] == c)
      return PUNCT_KINDS[i];
  return TOK_EOF;
}

/**
 * @brief Lex one punctuation character
 *
 * @param lx lexer
 * @return true on success
 */
static bool lex_punct(lexer_t *lx) {
  tok_kind_t kind = punct_kind(*lx->p);
  ++lx->p;
  return kind != TOK_EOF && push(lx, kind) != NULL;
}

/**
 * @brief Skip whitespace
 *
 * @param lx lexer
 * @return none
 */
static void skip_ws(lexer_t *lx) {
  while (isspace((unsigned char)*lx->p))
    ++lx->p;
}

/**
 * @brief Lex end of input, a string or a number
 *
 * @param lx lexer
 * @return true on success
 */
static bool lex_prim(lexer_t *lx) {
  if (*lx->p == '\0')
    return push(lx, TOK_EOF) != NULL;
  if (*lx->p == '"')
    return lex_string(lx);
  return lex_number(lx);
}

/**
 * @brief Whether a character starts a primitive token
 *
 * @param c character
 * @return true for end, string, number or minus
 */
static bool starts_prim(char c) {
  return c == '\0' || c == '"' || c == '-' || isdigit((unsigned char)c);
}

/**
 * @brief Lex one token
 *
 * @param lx lexer
 * @return true on success
 */
static bool lex_one(lexer_t *lx) {
  skip_ws(lx);
  if (starts_prim(*lx->p))
    return lex_prim(lx);
  if (isalpha((unsigned char)*lx->p))
    return lex_word(lx);
  return lex_punct(lx);
}

/**
 * @brief Tokenize the whole text
 *
 * @param text source
 * @return token count, 0 on error
 */
static int tokenize(const char *text) {
  lexer_t lx = {text, 0};
  while (lex_one(&lx))
    if (tokens[lx.count - 1].kind == TOK_EOF)
      return lx.count;
  return 0;
}

/**
 * @brief Token under the cursor
 *
 * @param ps parser
 * @return token
 */
static const token_t *peek(parser_t *ps) { return &ps->toks[ps->pos]; }

/**
 * @brief Consume and return the token under the cursor
 *
 * @param ps parser
 * @return token
 */
static const token_t *take(parser_t *ps) {
  const token_t *t = peek(ps);
  if (ps->pos < ps->count - 1)
    ++ps->pos;
  return t;
}

/**
 * @brief Consume a token when it has the wanted kind
 *
 * @param ps parser
 * @param kind wanted kind
 * @return true when consumed
 */
static bool accept(parser_t *ps, tok_kind_t kind) {
  if (peek(ps)->kind != kind)
    return false;
  take(ps);
  return true;
}

/**
 * @brief Clear one node's fields
 *
 * @param n node
 * @param type node kind
 * @return none
 */
static void node_clear(json_node_t *n, json_type_t type) {
  n->type = type, n->first = -1, n->next = -1;
  n->num = 0.0, n->str = NULL, n->len = 0, n->key = NULL, n->key_len = 0;
}

/**
 * @brief Allocate and clear one node
 *
 * @param ps parser
 * @param type node kind
 * @return node index, -1 when the pool is full
 */
static int node_new(parser_t *ps, json_type_t type) {
  if (ps->doc->count >= JSON_MAX)
    return ps->doc->ok = false, -1;
  int i = ps->doc->count++;
  node_clear(&ps->doc->nodes[i], type);
  return i;
}

/**
 * @brief Store a number token as a node
 *
 * @param ps parser
 * @param out node index
 * @param t token
 * @return true on success
 */
static bool store_number(parser_t *ps, int *out, const token_t *t) {
  *out = node_new(ps, JSON_NUM);
  if (*out < 0)
    return false;
  ps->doc->nodes[*out].num = t->num;
  return true;
}

/**
 * @brief Store a string token as a node
 *
 * @param ps parser
 * @param out node index
 * @param t token
 * @return true on success
 */
static bool store_string(parser_t *ps, int *out, const token_t *t) {
  *out = node_new(ps, JSON_STR);
  if (*out < 0)
    return false;
  ps->doc->nodes[*out].str = t->str, ps->doc->nodes[*out].len = t->len;
  return true;
}

/**
 * @brief Store true, false or null as a node
 *
 * @param ps parser
 * @param out node index
 * @param t token
 * @return true on success
 */
static bool store_literal(parser_t *ps, int *out, const token_t *t) {
  *out = node_new(ps, t->kind == TOK_NULL ? JSON_NULL : JSON_BOOL);
  if (*out < 0)
    return false;
  ps->doc->nodes[*out].num = t->kind == TOK_TRUE ? 1.0 : 0.0;
  return true;
}

/**
 * @brief Parse an object
 *
 * @param ps parser
 * @param out node index
 * @return true on success
 */
static bool parse_object(parser_t *ps, int *out);

/**
 * @brief Parse an array
 *
 * @param ps parser
 * @param out node index
 * @return true on success
 */
static bool parse_array(parser_t *ps, int *out);

/**
 * @brief Parse a string, number or literal
 *
 * @param ps parser
 * @param out node index
 * @param t token
 * @return true on success
 */
static bool parse_prim(parser_t *ps, int *out, const token_t *t) {
  if (t->kind == TOK_STRING)
    return store_string(ps, out, t);
  if (t->kind == TOK_NUMBER)
    return store_number(ps, out, t);
  return store_literal(ps, out, t);
}

/**
 * @brief Parse a container opener
 *
 * @param ps parser
 * @param t token
 * @param out node index
 * @return true on success, false when nested too deeply
 */
static bool parse_container(parser_t *ps, const token_t *t, int *out) {
  if (ps->depth++ >= JSON_DEPTH)
    return false;
  bool ok =
      t->kind == TOK_LBRACE ? parse_object(ps, out) : parse_array(ps, out);
  --ps->depth;
  return ok;
}

/**
 * @brief Parse any value
 *
 * @param ps parser
 * @param out node index
 * @return true on success
 */
static bool parse_value(parser_t *ps, int *out) {
  const token_t *t = take(ps);
  if (t->kind == TOK_LBRACE || t->kind == TOK_LBRACKET)
    return parse_container(ps, t, out);
  if (t->kind >= TOK_STRING && t->kind <= TOK_NULL)
    return parse_prim(ps, out, t);
  return false;
}

/**
 * @brief Attach a child after the last one
 *
 * @param nodes node pool
 * @param parent container index
 * @param value child index
 * @param last last child index
 * @return none
 */
static void attach(json_node_t *nodes, int parent, int value, int last) {
  if (last < 0)
    nodes[parent].first = value;
  else
    nodes[last].next = value;
}

/**
 * @brief Append a child to a container
 *
 * @param ps parser
 * @param parent container index
 * @param value child index
 * @param last last child index, updated
 * @return always true
 */
static bool link_child(parser_t *ps, int parent, int value, int *last) {
  attach(ps->doc->nodes, parent, value, *last);
  *last = value;
  return true;
}

/**
 * @brief Parse one array element
 *
 * @param ps parser
 * @param parent array index
 * @param last last element index, updated
 * @return true on success
 */
static bool parse_item(parser_t *ps, int parent, int *last) {
  if (*last >= 0 && !accept(ps, TOK_COMMA))
    return false;
  int value;
  if (!parse_value(ps, &value))
    return false;
  return link_child(ps, parent, value, last);
}

/**
 * @brief Parse the contents of an array or object
 *
 * @param ps parser
 * @param parent container index
 * @param close closing token kind
 * @return true on success
 */
static bool parse_items(parser_t *ps, int parent, tok_kind_t close) {
  int last = -1;
  while (!accept(ps, close))
    if (!parse_item(ps, parent, &last))
      return false;
  return true;
}

/**
 * @brief Parse an array
 *
 * @param ps parser
 * @param out node index
 * @return true on success
 */
static bool parse_array(parser_t *ps, int *out) {
  int parent = node_new(ps, JSON_ARR);
  if (parent < 0 || !parse_items(ps, parent, TOK_RBRACKET))
    return false;
  return *out = parent, true;
}

/**
 * @brief Parse an object key
 *
 * @param ps parser
 * @param out node index
 * @return true on success
 */
static bool parse_key(parser_t *ps, int *out) {
  const token_t *t = take(ps);
  if (t->kind != TOK_STRING)
    return false;
  return store_string(ps, out, t);
}

/**
 * @brief Attach a member value with its key
 *
 * @param ps parser
 * @param parent object index
 * @param key key node index
 * @param value value node index
 * @param last last member index, updated
 * @return always true
 */
static bool link_member(parser_t *ps, int parent, int key, int value,
                        int *last) {
  json_node_t *nodes = ps->doc->nodes;
  nodes[value].key = nodes[key].str;
  nodes[value].key_len = nodes[key].len;
  return link_child(ps, parent, value, last);
}

/**
 * @brief Parse a key, a colon and a value
 *
 * @param ps parser
 * @param key receives the key node index
 * @param value receives the value node index
 * @return true on success
 */
static bool parse_pair(parser_t *ps, int *key, int *value) {
  if (!parse_key(ps, key) || !accept(ps, TOK_COLON))
    return false;
  return parse_value(ps, value);
}

/**
 * @brief Parse one object member and link it
 *
 * @param ps parser
 * @param parent object index
 * @param last last member index, updated
 * @return true on success
 */
static bool parse_member(parser_t *ps, int parent, int *last) {
  if (*last >= 0 && !accept(ps, TOK_COMMA))
    return false;
  int key, value;
  if (!parse_pair(ps, &key, &value))
    return false;
  return link_member(ps, parent, key, value, last);
}

/**
 * @brief Parse the members of an object
 *
 * @param ps parser
 * @param parent object index
 * @return true on success
 */
static bool parse_members(parser_t *ps, int parent) {
  int last = -1;
  while (!accept(ps, TOK_RBRACE))
    if (!parse_member(ps, parent, &last))
      return false;
  return true;
}

/**
 * @brief Parse an object
 *
 * @param ps parser
 * @param out node index
 * @return true on success
 */
static bool parse_object(parser_t *ps, int *out) {
  int parent = node_new(ps, JSON_OBJ);
  if (parent < 0 || !parse_members(ps, parent))
    return false;
  return *out = parent, true;
}

bool json_parse(json_t *j, const char *text) {
  j->count = 0, j->root = -1, j->text = text, j->ok = true;
  int n = tokenize(text);
  if (n <= 0)
    return j->ok = false;
  parser_t ps = {j, tokens, n, 0, 0};
  return j->ok = parse_value(&ps, &j->root) && peek(&ps)->kind == TOK_EOF;
}

const json_node_t *json_root(const json_t *j) {
  if (!j->ok || j->root < 0)
    return NULL;
  return &j->nodes[j->root];
}

/**
 * @brief Whether a node's key matches
 *
 * @param n node
 * @param key key bytes
 * @param len key length
 * @return true on a match
 */
static bool key_is(const json_node_t *n, const char *key, size_t len) {
  return (size_t)n->key_len == len && n->key && memcmp(n->key, key, len) == 0;
}

const json_node_t *json_get(const json_t *j, const json_node_t *obj,
                            const char *key) {
  size_t n = strlen(key);
  for (int i = obj ? obj->first : -1; i >= 0; i = j->nodes[i].next)
    if (key_is(&j->nodes[i], key, n))
      return &j->nodes[i];
  return NULL;
}

const json_node_t *json_at(const json_t *j, const json_node_t *arr, int i) {
  int n = arr ? arr->first : -1;
  for (; n >= 0 && i > 0; --i)
    n = j->nodes[n].next;
  return n >= 0 ? &j->nodes[n] : NULL;
}

int json_child_count(const json_t *j, const json_node_t *v) {
  int n = 0;
  for (int i = v ? v->first : -1; i >= 0; i = j->nodes[i].next)
    ++n;
  return n;
}

double json_number(const json_node_t *v, double fallback) {
  if (v == NULL || v->type != JSON_NUM)
    return fallback;
  return v->num;
}

const char *json_string(const json_node_t *v, char *buf, int cap) {
  if (v == NULL || v->type != JSON_STR || v->len >= cap)
    return NULL;
  memcpy(buf, v->str, (size_t)v->len);
  buf[v->len] = '\0';
  return buf;
}
