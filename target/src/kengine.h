/**
 * @file kengine.h
 * @brief The whole library in one line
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

#ifndef KENGINE_H
#define KENGINE_H

// Changes when a program must be changed to work with a new library.
#define KENGINE_LIBRARY 1

// Files, names and numbers.
#include "codec.h"
#include "json.h"
#include "manifest.h"
#include "paths.h"
#include "safepath.h"
#include "textfile.h"

// Worlds made of cells.
#include "health.h"
#include "level.h"
#include "mover.h"
#include "path.h"
#include "rng.h"
#include "sectors.h"
#include "ticker.h"
#include "tiledmap.h"

// Pictures.
#include "appicon.h"
#include "menu.h"
#include "panel.h"
#include "shape.h"
#include "world.h"

// Measuring.
#include "frametime.h"
#include "laps.h"
#include "memuse.h"
#include "prof.h"
#include "stopwatch.h"

#endif // KENGINE_H
