/**
 * @file appicon.c
 * @brief Icon in the Dock or the taskbar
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

#include "appicon.h"
#ifdef __APPLE__
#include <objc/message.h>
#include <objc/runtime.h>

// How a message without a value, and one with a value, is sent to an object.
typedef id (*ask_fn)(id, SEL);
typedef id (*tell_fn)(id, SEL, const void *);

/**
 * @brief Send a message to a class or an object
 *
 * @param to receiver
 * @param name name of the message
 * @return answer
 */
static id ask(id to, const char *name) {
  return ((ask_fn)objc_msgSend)(to, sel_registerName(name));
}

/**
 * @brief Send a message with one value
 *
 * @param to receiver
 * @param name name of the message, with a colon at the end
 * @param value value
 * @return answer
 */
static id tell(id to, const char *name, const void *value) {
  return ((tell_fn)objc_msgSend)(to, sel_registerName(name), value);
}

/**
 * @brief Load a picture the way macOS keeps it
 *
 * @param path picture file
 * @return picture, or NULL when there is none
 */
static id load_picture(const char *path) {
  id text = ask((id)objc_getClass("NSString"), "alloc");
  text = tell(text, "initWithUTF8String:", path);
  id picture = ask((id)objc_getClass("NSImage"), "alloc");
  picture = tell(picture, "initWithContentsOfFile:", text);
  return ask(text, "release"), picture;
}

bool appicon_set(const char *path) {
  id picture = load_picture(path);
  if (picture == NULL)
    return false;
  id app = ask((id)objc_getClass("NSApplication"), "sharedApplication");
  return tell(app, "setApplicationIconImage:", picture), true;
}
#else
#include "raylib.h"

// Four bytes for each pixel, as SetWindowIcon wants it.
#define FORMAT PIXELFORMAT_UNCOMPRESSED_R8G8B8A8

bool appicon_set(const char *path) {
  Image image = LoadImage(path);
  bool ok = IsImageValid(image);
  if (ok)
    ImageFormat(&image, FORMAT), SetWindowIcon(image);
  return UnloadImage(image), ok;
}
#endif
