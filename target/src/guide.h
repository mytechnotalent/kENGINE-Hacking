/**
 * @file guide.h
 * @brief Header for the computer that plays Lantern Cave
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

#ifndef GUIDE_H
#define GUIDE_H

#include "cave.h"

/**
 * @brief Decide the next step
 *
 * The guide sees what the player sees. It walks to the nearest dark lamp, then
 * to the way out, and keeps away from the shades.
 *
 * @param c cave
 * @return step, 0 and 0 to wait
 */
cell_t guide_step(const cave_t *c);

/**
 * @brief Whether the guide wins a cave
 *
 * @param c cave, not changed
 * @param turns receives the turns it took
 * @return true when it reached the way out
 */
bool guide_wins(const cave_t *c, int *turns);

#endif // GUIDE_H
