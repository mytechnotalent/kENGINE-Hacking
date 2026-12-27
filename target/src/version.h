/**
 * @file version.h
 * @brief The one version number of the game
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

#ifndef VERSION_H
#define VERSION_H

// The version is written here and nowhere else.
// Major: raise it when the game becomes a really different one. Save files
// have a version of their own, see savegame.h.
#define VERSION_MAJOR 1
// Minor: raise it for something new, and set the patch back to 0.
#define VERSION_MINOR 2
// Patch: raise it when a release only fixes bugs.
#define VERSION_PATCH 0

// Turn a number into text. Two steps, so that the macro is replaced first.
#define VERSION_QUOTE(n) #n
#define VERSION_WORD(n) VERSION_QUOTE(n)

// The version as text, such as "1.2.0".
#define VERSION_TEXT                                                           \
  VERSION_WORD(VERSION_MAJOR)                                                  \
  "." VERSION_WORD(VERSION_MINOR) "." VERSION_WORD(VERSION_PATCH)
// Title of the window.
#define VERSION_TITLE "kENGINE " VERSION_TEXT

#endif // VERSION_H
