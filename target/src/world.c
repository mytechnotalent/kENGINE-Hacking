/**
 * @file world.c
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

#include "world.h"
#include "raymath.h"
#include "shape.h"
#include <string.h>

// Distance at which light has faded.
#define FADE 20.0f
// Smallest brightness.
#define DARKEST 0.12f
// Place of the colors among the buffers of a mesh.
#define COLORS 3

// Tile picture, drawn with the normal shader of raylib.
static Material material;
// Triangles of the level, and the level they were made from.
static shape_t shape;
static level_t drawn;
// The same triangles in the memory of the graphics card.
static Mesh mesh;

bool world_load(const char *tiles) {
  Texture2D picture = LoadTexture(tiles);
  SetTextureFilter(picture, TEXTURE_FILTER_POINT);
  material = LoadMaterialDefault();
  SetMaterialTexture(&material, MATERIAL_MAP_DIFFUSE, picture);
  return picture.id != 0;
}

/**
 * @brief Free the triangles on the graphics card
 *
 * The arrays belong to shape, so UnloadMesh must not free them.
 *
 * @param none
 * @return none
 */
static void unload_mesh(void) {
  mesh.vertices = mesh.texcoords = NULL, mesh.colors = NULL;
  if (mesh.vboId != NULL)
    UnloadMesh(mesh);
  mesh = (Mesh){0};
}

void world_unload(void) {
  unload_mesh(), shape_free(&shape);
  UnloadMaterial(material);
}

float world_light(float d) { return Clamp(1.0f - d / FADE, DARKEST, 1.0f); }

int world_corners(void) { return shape.count; }

/**
 * @brief Copy the triangles to the graphics card
 *
 * @param none
 * @return none
 */
static void send_mesh(void) {
  unload_mesh();
  mesh.vertexCount = shape.count, mesh.triangleCount = shape.count / 3;
  mesh.vertices = (float *)shape.pos, mesh.texcoords = (float *)shape.uv;
  mesh.colors = (unsigned char *)shape.color;
  UploadMesh(&mesh, true);
}

/**
 * @brief Whether the triangles fit the level as it is now
 *
 * @param l level
 * @return false after another level was loaded and while something moves
 */
static bool current(const level_t *l) {
  return memcmp(drawn.live, l->live, sizeof(l->live)) == 0 &&
         memcmp(&drawn.map, &l->map, sizeof(l->map)) == 0;
}

/**
 * @brief Collect all triangles of a level that has changed and send them
 *
 * @param l level
 * @param eye viewer
 * @return none
 */
static void renew(const level_t *l, Vector3 eye) {
  memcpy(&drawn, l, sizeof(drawn)), shape_build(&shape, l);
  shape_light(&shape, eye);
  shape.count > 0 ? send_mesh() : unload_mesh();
}

/**
 * @brief Send only the light, for a level that has not changed
 *
 * @param eye viewer
 * @return none
 */
static void relight(Vector3 eye) {
  shape_light(&shape, eye);
  int size = shape.count * (int)sizeof(Color);
  if (size > 0)
    UpdateMeshBuffer(mesh, COLORS, shape.color, size, 0);
}

void world_draw(const level_t *l, Vector3 eye) {
  current(l) ? relight(eye) : renew(l, eye);
  if (shape.count > 0)
    DrawMesh(mesh, material, MatrixIdentity());
}
