/**
 * @file canvas.c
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

#include "canvas.h"
#include "codec.h"
#ifdef __APPLE__
#define GL_SILENCE_DEPRECATION
#include "rlgl.h"
#include <OpenGL/OpenGL.h>
#include <OpenGL/gl3.h>
#include <dlfcn.h>
#endif

// The picture.
static RenderTexture2D target;

#ifdef __APPLE__
// Wishes for the graphics card: OpenGL 3.2 or newer, no software drawing.
static const CGLPixelFormatAttribute WISHES[] = {
    kCGLPFAOpenGLProfile, (CGLPixelFormatAttribute)kCGLOGLPVersion_3_2_Core,
    kCGLPFAAccelerated, (CGLPixelFormatAttribute)0};

/**
 * @brief Find an OpenGL function by its name
 *
 * @param name name
 * @return address, NULL when unknown
 */
static void *find(const char *name) { return dlsym(RTLD_DEFAULT, name); }

/**
 * @brief Make a context, which holds everything OpenGL remembers
 *
 * @param none
 * @return context, NULL when no graphics card fits the wishes
 */
static CGLContextObj make_context(void) {
  CGLPixelFormatObj format = NULL;
  CGLContextObj context = NULL;
  GLint count;
  CGLChoosePixelFormat(WISHES, &format, &count);
  return CGLCreateContext(format, NULL, &context) == 0 ? context : NULL;
}

/**
 * @brief Talk to the graphics card without any window
 *
 * @param none
 * @return true on success
 */
static bool connect_card(void) {
  CGLContextObj context = make_context();
  if (context == NULL)
    return false;
  CGLSetCurrentContext(context), rlLoadExtensions((void *)find);
  return rlglInit(CANVAS_W, CANVAS_H_PX), true;
}

void canvas_wait(void) { glFinish(); }
#else
/**
 * @brief Open a window that stays hidden
 *
 * @param none
 * @return true on success
 */
static bool connect_card(void) {
  SetConfigFlags(FLAG_WINDOW_HIDDEN);
  InitWindow(CANVAS_W, CANVAS_H_PX, "canvas");
  return IsWindowReady();
}

void canvas_wait(void) { UnloadImage(canvas_copy()); }
#endif

bool canvas_open(void) {
  SetTraceLogLevel(LOG_WARNING);
  if (!connect_card())
    return false;
  target = LoadRenderTexture(CANVAS_W, CANVAS_H_PX);
  return target.id != 0;
}

void canvas_begin(Camera3D c) {
  BeginTextureMode(target);
  ClearBackground(BLACK);
  BeginMode3D(c);
}

void canvas_end(void) { EndMode3D(), EndTextureMode(); }

Image canvas_copy(void) {
  Image i = LoadImageFromTexture(target.texture);
  ImageFlipVertical(&i);
  return i;
}

uint32_t canvas_crc(void) {
  Image i = canvas_copy();
  size_t bytes = (size_t)GetPixelDataSize(i.width, i.height, i.format);
  uint32_t crc = codec_crc(i.data, bytes);
  return UnloadImage(i), crc;
}
