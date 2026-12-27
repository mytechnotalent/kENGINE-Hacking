/**
 * @file canvas.h
 * @brief A picture to draw into without showing a window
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

#ifndef CANVAS_H
#define CANVAS_H

#include "raylib.h"
#include <stdint.h>

// Size of the picture, the same as the window of the game.
#define CANVAS_W 1280
#define CANVAS_H_PX 720

/**
 * @brief Prepare the graphics card and the picture
 *
 * @param none
 * @return false when there is no graphics card to draw with
 */
bool canvas_open(void);

/**
 * @brief Start an empty picture seen through a camera
 *
 * @param c camera
 * @return none
 */
void canvas_begin(Camera3D c);

/**
 * @brief End the picture and send it to the graphics card
 *
 * @param none
 * @return none
 */
void canvas_end(void);

/**
 * @brief Wait until the graphics card has finished
 *
 * @param none
 * @return none
 */
void canvas_wait(void);

/**
 * @brief Copy the picture out of the graphics card
 *
 * @param none
 * @return picture, free it with UnloadImage
 */
Image canvas_copy(void);

/**
 * @brief Checksum of the picture
 *
 * @param none
 * @return CRC-32 of all pixels, equal for equal pictures
 */
uint32_t canvas_crc(void);

#endif // CANVAS_H
