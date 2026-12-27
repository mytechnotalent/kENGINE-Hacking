/**
 * @file world.h
 * @brief Draws the floors, ceilings and walls of a level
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

#ifndef WORLD_H
#define WORLD_H

#include "level.h"

/**
 * @brief Load the tile picture
 *
 * @param tiles file with 4 by 4 tiles
 * @return true on success
 */
bool world_load(const char *tiles);

/**
 * @brief Free the tile picture
 *
 * @param none
 * @return none
 */
void world_unload(void);

/**
 * @brief Draw every floor, ceiling and wall at its current height
 *
 * Call it between BeginMode3D and EndMode3D. The triangles stay in the memory
 * of the graphics card until a height changes or another level comes.
 *
 * @param l level
 * @param eye viewer, far surfaces are drawn darker
 * @return none
 */
void world_draw(const level_t *l, Vector3 eye);

/**
 * @brief Corners of the triangles that the graphics card keeps
 *
 * @param none
 * @return count
 */
int world_corners(void);

/**
 * @brief Brightness of a surface at a distance
 *
 * @param d distance in units
 * @return 0.12 far away to 1 at the eye
 */
float world_light(float d);

#endif // WORLD_H
