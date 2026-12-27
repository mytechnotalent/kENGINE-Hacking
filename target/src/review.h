/**
 * @file review.h
 * @brief Compares a measurement with an earlier one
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

#ifndef REVIEW_H
#define REVIEW_H

#include <stdbool.h>

// Most results in one file.
#define RESULT_MAX 32
// Longest name including the end.
#define RESULT_NAME 40

/**
 * @brief One measured value, smaller is better
 */
typedef struct {
  float value;            // Value.
  char name[RESULT_NAME]; // What was measured.
} result_t;

/**
 * @brief All values of one measurement
 */
typedef struct {
  result_t list[RESULT_MAX]; // Results.
  int count;                 // Results stored.
} results_t;

/**
 * @brief What a comparison says
 */
typedef enum {
  VERDICT_SAME,   // The difference may be chance.
  VERDICT_BETTER, // Clearly smaller than before.
  VERDICT_WORSE,  // Clearly larger than before.
  VERDICT_NEW,    // There is no earlier value.
} verdict_t;

/**
 * @brief Add a value
 *
 * @param r results
 * @param name name, cut when it is too long
 * @param value value
 * @return false when all places are taken
 */
bool results_add(results_t *r, const char *name, float value);

/**
 * @brief Find a value by its name
 *
 * @param r results
 * @param name name
 * @return result, NULL when unknown
 */
const result_t *results_find(const results_t *r, const char *name);

/**
 * @brief Write one line for every value
 *
 * @param r results
 * @param path file
 * @return true when everything was written
 */
bool results_save(const results_t *r, const char *path);

/**
 * @brief Read the lines of results_save
 *
 * @param r results, replaced
 * @param path file
 * @return false without the file, or when a line makes no sense
 */
bool results_load(results_t *r, const char *path);

/**
 * @brief Compare a new value with the earlier results
 *
 * @param before earlier results
 * @param now new result
 * @param noise difference that may be chance, in percent
 * @return verdict
 */
verdict_t review(const results_t *before, const result_t *now, float noise);

/**
 * @brief Word for a verdict
 *
 * @param v verdict
 * @return text
 */
const char *verdict_name(verdict_t v);

#endif // REVIEW_H
