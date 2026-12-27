/**
 * @file tape.h
 * @brief Header for recording and watching in the game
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

#ifndef TAPE_H
#define TAPE_H

#include "demo.h"
#include <stdio.h>

// The demo of the last level, in the user folder.
#define TAPE_FILE "last.dem"

/**
 * @brief Record the level that begins now
 *
 * @param f run
 * @return none
 */
void tape_record(const flow_t *f);

/**
 * @brief Watch a demo from its first step
 *
 * @param path file
 * @param f run, replaced on success
 * @param s simulation, replaced on success
 * @return DEMO_OK, or why it cannot be watched
 */
demo_state_t tape_watch(const char *path, flow_t *f, sim_t *s);

/**
 * @brief Neither record nor watch from now on
 *
 * After a save was loaded the beginning of the level is missing, so the rest
 * is not worth recording. The campaign from before a demo is chosen again.
 *
 * @param none
 * @return none
 */
void tape_off(void);

/**
 * @brief Whether a demo is being watched
 *
 * @param none
 * @return true until tape_off
 */
bool tape_watching(void);

/**
 * @brief Whether the demo that is being watched has no more steps
 *
 * @param none
 * @return true after the last one
 */
bool tape_over(void);

/**
 * @brief Record a command, or replace it by the one of the demo
 *
 * @param c command that sim_tick will receive
 * @return false when the demo has no more steps
 */
bool tape_step(cmd_t *c);

/**
 * @brief Store what was recorded, or compare the end of the demo; then stop
 *
 * @param s simulation at the end of the level
 * @param path file for the recording
 * @return text for the player, "" after a recording
 */
const char *tape_end(const sim_t *s, const char *path);

/**
 * @brief Play a demo without a window and print what happens
 *
 * @param path file
 * @param out receives the lines
 * @return true when it ended exactly as recorded
 */
bool tape_report(const char *path, FILE *out);

#endif // TAPE_H
