/**
 * @file json.h
 * @brief Header for the small JSON parser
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

#ifndef JSON_H
#define JSON_H

#include <stdbool.h>

// Maximum nodes in one document.
#define JSON_MAX 20480

/**
 * @brief Kinds of JSON value
 */
typedef enum {
  JSON_NULL, // null
  JSON_BOOL, // true or false
  JSON_NUM,  // number
  JSON_STR,  // string
  JSON_ARR,  // array
  JSON_OBJ,  // object
} json_type_t;

/**
 * @brief One parsed value
 */
typedef struct {
  json_type_t type; // Kind.
  int first;        // First child, -1 when none.
  int next;         // Next sibling, -1 when none.
  double num;       // Number, or 1/0 for booleans.
  const char *str;  // String bytes in the source.
  int len;          // String length.
  const char *key;  // Member key bytes, NULL outside objects.
  int key_len;      // Member key length.
} json_node_t;

/**
 * @brief A parsed document, borrowing the source text
 */
typedef struct {
  json_node_t nodes[JSON_MAX]; // Node pool.
  int count;                   // Nodes used.
  int root;                    // Root node index.
  const char *text;            // Source text.
  bool ok;                     // False after any error.
} json_t;

/**
 * @brief Parse a whole document
 *
 * Strings are stored as slices of the source; escape sequences are not
 * decoded.
 *
 * @param j document
 * @param text source text, must outlive the document
 * @return true on success
 */
bool json_parse(json_t *j, const char *text);

/**
 * @brief Root value
 *
 * @param j document
 * @return root, or NULL after a failed parse
 */
const json_node_t *json_root(const json_t *j);

/**
 * @brief Member of an object by key
 *
 * @param j document
 * @param obj object node, NULL finds nothing
 * @param key member name
 * @return member value, or NULL
 */
const json_node_t *json_get(const json_t *j, const json_node_t *obj,
                            const char *key);

/**
 * @brief Element of an array by index
 *
 * @param j document
 * @param arr array node, NULL has no elements
 * @param i index
 * @return element, or NULL when out of range
 */
const json_node_t *json_at(const json_t *j, const json_node_t *arr, int i);

/**
 * @brief Number of children of an array or object
 *
 * @param j document
 * @param v array or object, NULL counts as empty
 * @return child count
 */
int json_child_count(const json_t *j, const json_node_t *v);

/**
 * @brief Number value with a fallback
 *
 * @param v node
 * @param fallback value when v is not a number
 * @return number
 */
double json_number(const json_node_t *v, double fallback);

/**
 * @brief Copy a string value into a buffer
 *
 * @param v node
 * @param buf destination
 * @param cap buffer capacity
 * @return buf, or NULL when v is not a string or does not fit
 */
const char *json_string(const json_node_t *v, char *buf, int cap);

#endif // JSON_H
