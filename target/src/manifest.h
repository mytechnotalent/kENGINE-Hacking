/**
 * @file manifest.h
 * @brief The list of all files the game needs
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

#ifndef MANIFEST_H
#define MANIFEST_H

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

// The list itself, seen from the folder of the game.
#define MANIFEST_FILE "assets/manifest.txt"
// Most files in the list.
#define ASSET_MAX 64
// Longest path including the end.
#define ASSET_PATH 96

/**
 * @brief One file as it should be
 */
typedef struct {
  char path[ASSET_PATH]; // Path from the folder of the game.
  long size;             // Bytes.
  uint32_t crc;          // Checksum of the bytes.
} asset_t;

/**
 * @brief All files
 */
typedef struct {
  asset_t list[ASSET_MAX]; // Files.
  int count;               // Files stored.
} manifest_t;

/**
 * @brief How a file compares with the list
 */
typedef enum {
  ASSET_GOOD,    // As it should be.
  ASSET_MISSING, // Cannot be opened.
  ASSET_CHANGED, // Other size or other bytes.
} asset_state_t;

/**
 * @brief Measure a file and add it to the list
 *
 * @param m list
 * @param root folder of the game
 * @param path path from there, without spaces
 * @return false when the file cannot be read or does not fit into the list
 */
bool manifest_add(manifest_t *m, const char *root, const char *path);

/**
 * @brief Write the list, one line for every file
 *
 * @param m list
 * @param path file
 * @return true when everything was written
 */
bool manifest_save(const manifest_t *m, const char *path);

/**
 * @brief Read a list
 *
 * @param m list, replaced
 * @param path file
 * @return false without the file, when it is empty or a line makes no sense
 */
bool manifest_load(manifest_t *m, const char *path);

/**
 * @brief Compare one file with the list
 *
 * @param a entry of the list
 * @param root folder of the game
 * @return state
 */
asset_state_t manifest_state(const asset_t *a, const char *root);

/**
 * @brief Compare all files and name every bad one
 *
 * @param m list
 * @param root folder of the game
 * @param out receives one line for every bad file
 * @return number of bad files
 */
int manifest_check(const manifest_t *m, const char *root, FILE *out);

/**
 * @brief Read the list of a folder and compare all files with it
 *
 * @param root folder of the game
 * @param out receives what is wrong
 * @return true when the list is there and every file is as it should be
 */
bool manifest_ready(const char *root, FILE *out);

#endif // MANIFEST_H
