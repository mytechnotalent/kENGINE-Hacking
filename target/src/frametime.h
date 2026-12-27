/**
 * @file frametime.h
 * @brief The last frame times and what they say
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

#ifndef FRAMETIME_H
#define FRAMETIME_H

// Frames remembered: 4 seconds at 60 frames per second.
#define FRAMES_KEPT 240

/**
 * @brief What a list of times says, in milliseconds
 */
typedef struct {
  float average; // Sum divided by count.
  float slow;    // 99 of 100 frames are not slower than this.
  float worst;   // The slowest frame.
} pace_t;

/**
 * @brief The last FRAMES_KEPT frame times
 */
typedef struct {
  float ms[FRAMES_KEPT]; // Times in milliseconds.
  int count;             // Times stored.
  int next;              // Place of the next one.
} frametime_t;

/**
 * @brief Remember one frame, and forget the oldest when all places are taken
 *
 * @param f frame times, all zero at the start
 * @param ms length of the frame in milliseconds
 * @return none
 */
void frametime_add(frametime_t *f, float ms);

/**
 * @brief Judge the remembered frames
 *
 * @param f frame times
 * @return average, slow and worst, all 0 without frames
 */
pace_t frametime_pace(const frametime_t *f);

/**
 * @brief Judge a list of times
 *
 * @param ms times, sorted by this function
 * @param n number of times
 * @return average, slow and worst, all 0 when n is 0
 */
pace_t pace_of(float *ms, int n);

/**
 * @brief Frames per second at a frame time
 *
 * @param ms milliseconds per frame
 * @return frames per second, 0 when ms is not positive
 */
float pace_rate(float ms);

#endif // FRAMETIME_H
