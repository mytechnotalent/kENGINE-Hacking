/**
 * @file shape.h
 * @brief The floors, ceilings and walls of a level as triangles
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

#ifndef SHAPE_H
#define SHAPE_H

#include "level.h"

/**
 * @brief Corners of triangles, three after each other make one triangle
 */
typedef struct {
  Vector3 *pos; // Places, y is height.
  Vector2 *uv;  // Places in the tile picture, 0 to 1.
  float *light; // Brightness before distance, 0 to 1.
  Color *color; // Brightness at the distance of the viewer.
  int count;    // Corners stored.
  int capacity; // Corners that fit.
} shape_t;

/**
 * @brief Collect every visible surface at its current height
 *
 * @param s shape, all zero before the first call, its memory is used again
 * @param l level
 * @return false when there is not enough memory
 */
bool shape_build(shape_t *s, const level_t *l);

/**
 * @brief Compute the light of every corner for a viewer
 *
 * @param s shape
 * @param eye viewer, far corners become darker
 * @return none
 */
void shape_light(shape_t *s, Vector3 eye);

/**
 * @brief Free the memory
 *
 * @param s shape, empty after this
 * @return none
 */
void shape_free(shape_t *s);

#endif // SHAPE_H
