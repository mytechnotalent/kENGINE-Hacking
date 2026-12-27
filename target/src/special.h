/**
 * @file special.h
 * @brief What the lines of a map do in this game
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

#ifndef SPECIAL_H
#define SPECIAL_H

/**
 * @brief What a linedef does, stored in its special property
 */
typedef enum {
  SP_NONE,        // Nothing.
  SP_DOOR,        // Use: open the door with this tag.
  SP_LIFT,        // Use or walk: lower the lift with this tag.
  SP_EXIT,        // Use or walk: finish the level.
  SP_DOOR_RED,    // Use: open with the red key.
  SP_DOOR_BLUE,   // Use: open with the blue key.
  SP_DOOR_YELLOW, // Use: open with the yellow key.
  SP_SECRET,      // Walk: count a secret once.
  SP_TELEPORT,    // Walk: go to the sector with this tag.
} special_t;

#endif // SPECIAL_H
