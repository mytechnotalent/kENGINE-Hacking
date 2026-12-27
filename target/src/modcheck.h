/**
 * @file modcheck.h
 * @brief Header for the check of a replaced file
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

#ifndef MODCHECK_H
#define MODCHECK_H

// Largest picture, sound and map in bytes.
#define MOD_FILE_MAX (4 * 1024 * 1024)
// Longest sound in seconds.
#define MOD_SECONDS 10.0f

/**
 * @brief Whether a file can take the place of a file of the game
 *
 * A picture must have the size of the original, a sound must be short, and a
 * map must pass the same check as the maps of a pack.
 *
 * @param original file of the game
 * @param path file that wants to replace it
 * @return NULL when it fits, otherwise the reason
 */
const char *modcheck_problem(const char *original, const char *path);

#endif // MODCHECK_H
