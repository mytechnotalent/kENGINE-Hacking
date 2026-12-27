/**
 * @file menu.h
 * @brief Header for a list the player can pick from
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

#ifndef MENU_H
#define MENU_H

/**
 * @brief Move the pick, going from the last row to the first and back
 *
 * @param pick current row
 * @param count number of rows
 * @param step 1 down, -1 up, 0 stay
 * @return new row
 */
int menu_move(int pick, int count, int step);

/**
 * @brief Draw a title over a dark screen
 *
 * @param title text
 * @return none
 */
void menu_title(const char *title);

/**
 * @brief Draw one row of a menu
 *
 * @param row row number from 0
 * @param text text on the left
 * @param value text on the right, may be empty
 * @param picked true for the current row
 * @return none
 */
void menu_row(int row, const char *text, const char *value, int picked);

/**
 * @brief Draw a line of small text in the middle
 *
 * @param at height on the screen, 0 to 1
 * @param text text
 * @return none
 */
void menu_note(float at, const char *text);

#endif // MENU_H
