/**
 * @file parcel.h
 * @brief Header for the name and the checksum of a release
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

#ifndef PARCEL_H
#define PARCEL_H

#include <stdbool.h>
#include <stddef.h>

// Room for a checksum: 64 characters and the end of the text.
#define PARCEL_HASH 65

/**
 * @brief Name of a release, such as "kENGINE-1.0.0-macos-arm64"
 *
 * @param out receives the name without an ending
 * @param size room in out
 * @param system system it runs on
 * @param machine kind of processor
 * @return false when the name does not fit
 */
bool parcel_name(char *out, size_t size, const char *system,
                 const char *machine);

/**
 * @brief SHA-256 checksum of a file
 *
 * @param path file
 * @param out receives 64 characters, room for PARCEL_HASH
 * @return false when the file cannot be read or is empty
 */
bool parcel_hash(const char *path, char *out);

/**
 * @brief Whether a file still has the checksum written next to it
 *
 * The checksum is in a file with the same name and ".sha256" at the end.
 *
 * @param path file
 * @return true when both agree
 */
bool parcel_check(const char *path);

#endif // PARCEL_H
