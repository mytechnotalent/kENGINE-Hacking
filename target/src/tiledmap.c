/**
 * @file tiledmap.c
 * @brief The Tiled map loader
 * @author Kevin Thomas
 * @date 2026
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
 * FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER
 * DEALINGS IN THE SOFTWARE.
 */

#include "tiledmap.h"
#include "json.h"
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

// Tiled's GID flag bits.
#define GID_MASK 0x1FFFFFFFu
// Largest raw GID.
#define GID_MAX 4294967295.0
// Default ceiling when a definition omits it.
#define DEFAULT_CEIL 3.0f
// Largest number the loader accepts, far inside the range of an int.
#define NUM_LIMIT 1.0e9
// Smallest and largest tile in pixels. Positions are divided by it, so a value
// close to 0 would give positions that no int can hold.
#define TILE_MIN 1.0f
#define TILE_LIMIT 4096.0f
// Number of tile layers.
#define GRIDS 4

// Document of the map being read, kept alive for the load.
static json_t doc;
// Tile layers in the order grid_of returns them.
static const char *const GRID_NAMES[GRIDS] = {"sectors", "walls", "floors",
                                              "ceilings"};
// Text by load result.
static const char *const ERRORS[] = {"ok",
                                     "missing, not JSON, or too large",
                                     "missing or unknown schema_version",
                                     "bad map size",
                                     "missing or bad tile layer",
                                     "cell uses an undefined sector",
                                     "no player_start"};

/**
 * @brief First child of an array that may be missing
 *
 * @param j document
 * @param arr array node, or NULL
 * @return first child, or NULL
 */
static const json_node_t *first_of(const json_t *j, const json_node_t *arr) {
  return arr && arr->first >= 0 ? &j->nodes[arr->first] : NULL;
}

/**
 * @brief Next child after this one
 *
 * @param j document
 * @param n child node
 * @return next child, or NULL
 */
static const json_node_t *next_of(const json_t *j, const json_node_t *n) {
  return n->next >= 0 ? &j->nodes[n->next] : NULL;
}

/**
 * @brief Read a number, refusing infinite, not-a-number and huge values
 *
 * @param v node, or NULL
 * @param fallback value when absent or refused
 * @return number
 */
static double number_of(const json_node_t *v, double fallback) {
  double n = json_number(v, fallback);
  return n >= -NUM_LIMIT && n <= NUM_LIMIT ? n : fallback;
}

/**
 * @brief Whether an object's name equals a string
 *
 * @param j document
 * @param obj object node
 * @param want expected name
 * @return true on a match
 */
static bool name_is(const json_t *j, const json_node_t *obj, const char *want) {
  char buf[THING_NAME];
  return json_string(json_get(j, obj, "name"), buf, sizeof(buf)) != NULL &&
         strcmp(buf, want) == 0;
}

/**
 * @brief First child of an array with a given name
 *
 * @param j document
 * @param arr array node, or NULL
 * @param name wanted name
 * @return child, or NULL
 */
static const json_node_t *named_child(const json_t *j, const json_node_t *arr,
                                      const char *name) {
  for (const json_node_t *n = first_of(j, arr); n; n = next_of(j, n))
    if (name_is(j, n, name))
      return n;
  return NULL;
}

/**
 * @brief Read a numeric custom property
 *
 * @param j document
 * @param obj object with a properties array
 * @param key property name
 * @param fallback value when absent
 * @return number
 */
static double prop_num(const json_t *j, const json_node_t *obj, const char *key,
                       double fallback) {
  const json_node_t *p = named_child(j, json_get(j, obj, "properties"), key);
  return number_of(json_get(j, p, "value"), fallback);
}

/**
 * @brief Whether the grid is positive and fits MAP_MAX
 *
 * @param w width
 * @param h height
 * @return true when usable
 */
static bool size_ok(int w, int h) { return w > 0 && h > 0 && w <= MAP_MAX / h; }

/**
 * @brief Read the grid size and the tile size
 *
 * @param m map
 * @param j document
 * @param root root object
 * @return none
 */
static void read_header(tiled_map_t *m, const json_t *j,
                        const json_node_t *root) {
  m->width = (int)number_of(json_get(j, root, "width"), 0);
  m->height = (int)number_of(json_get(j, root, "height"), 0);
  m->tile = (float)number_of(json_get(j, root, "tilewidth"), 1);
}

/**
 * @brief Check the schema version, the size and the tile size
 *
 * @param m map with its header read
 * @param j document
 * @param root root object
 * @return TILED_OK, TILED_SCHEMA or TILED_SIZE
 */
static tiled_error_t check_header(const tiled_map_t *m, const json_t *j,
                                  const json_node_t *root) {
  if ((int)prop_num(j, root, "schema_version", 0) != MAP_SCHEMA)
    return TILED_SCHEMA;
  bool tile = m->tile >= TILE_MIN && m->tile <= TILE_LIMIT;
  return size_ok(m->width, m->height) && tile ? TILED_OK : TILED_SIZE;
}

/**
 * @brief Read one GID and strip its flip flags
 *
 * @param v node
 * @param out receives the tile id
 * @return true when the node is a number a GID can hold
 */
static bool read_gid(const json_node_t *v, int *out) {
  double n = json_number(v, -1);
  if (!(n >= 0 && n <= GID_MAX))
    return false;
  *out = (int)((uint32_t)n & GID_MASK);
  return true;
}

/**
 * @brief Copy a tile layer's data
 *
 * @param out receives the ids
 * @param n cells expected
 * @param j document
 * @param layer layer node, or NULL
 * @return true when the layer has exactly n valid GIDs
 */
static bool read_grid(int *out, int n, const json_t *j,
                      const json_node_t *layer) {
  const json_node_t *v = first_of(j, json_get(j, layer, "data"));
  int i = 0;
  for (; v && i < n && read_gid(v, &out[i]); ++i)
    v = next_of(j, v);
  return v == NULL && i == n;
}

/**
 * @brief Destination of a tile layer
 *
 * @param m map
 * @param i index into GRID_NAMES
 * @return cell array
 */
static int *grid_of(tiled_map_t *m, int i) {
  int *const grids[GRIDS] = {m->cells, m->walls, m->floors, m->ceilings};
  return grids[i];
}

/**
 * @brief Read the four tile layers
 *
 * @param m map
 * @param j document
 * @param layers layers array
 * @return true when all are present and complete
 */
static bool read_grids(tiled_map_t *m, const json_t *j,
                       const json_node_t *layers) {
  int n = m->width * m->height;
  for (int i = 0; i < GRIDS; ++i)
    if (!read_grid(grid_of(m, i), n, j, named_child(j, layers, GRID_NAMES[i])))
      return false;
  return true;
}

/**
 * @brief Build a sector definition from an object
 *
 * @param j document
 * @param o object
 * @return definition
 */
static sector_def_t read_def(const json_t *j, const json_node_t *o) {
  return (sector_def_t){(float)prop_num(j, o, "floor", 0),
                        (float)prop_num(j, o, "ceil", DEFAULT_CEIL),
                        (int)prop_num(j, o, "tag", 0)};
}

/**
 * @brief Add one sector definition object
 *
 * @param m map
 * @param j document
 * @param o object
 * @return none
 */
static void add_def(tiled_map_t *m, const json_t *j, const json_node_t *o) {
  int id = (int)prop_num(j, o, "id", 0);
  if (id <= 0 || id >= DEF_MAX)
    return;
  m->defs[id] = read_def(j, o), m->defined[id] = true;
  if (id >= m->def_count)
    m->def_count = id + 1;
}

/**
 * @brief Copy a string member when it is present and not empty
 *
 * @param v node, or NULL
 * @param buf destination
 * @param cap capacity
 * @return true when copied
 */
static bool read_text(const json_node_t *v, char *buf, int cap) {
  return json_string(v, buf, cap) != NULL && buf[0] != '\0';
}

/**
 * @brief Copy an object's type, or its name when the type is empty
 *
 * @param j document
 * @param o object
 * @param buf destination
 * @param cap capacity
 * @return true when one was found
 */
static bool read_type(const json_t *j, const json_node_t *o, char *buf,
                      int cap) {
  return read_text(json_get(j, o, "type"), buf, cap) ||
         read_text(json_get(j, o, "name"), buf, cap);
}

/**
 * @brief Position of an object in cells
 *
 * @param j document
 * @param o object with x and y in pixels
 * @param tile tile size in pixels
 * @return position, with its fraction
 */
static Vector2 position_of(const json_t *j, const json_node_t *o, float tile) {
  return (Vector2){(float)number_of(json_get(j, o, "x"), 0) / tile,
                   (float)number_of(json_get(j, o, "y"), 0) / tile};
}

/**
 * @brief Store one named thing
 *
 * @param m map
 * @param cell cell
 * @param type type name
 * @return none
 */
static void store_thing(tiled_map_t *m, Vector2 cell, const char *type) {
  thing_t *t = &m->things[m->thing_count++];
  t->x = (int)cell.x, t->y = (int)cell.y;
  snprintf(t->type, sizeof(t->type), "%s", type);
}

/**
 * @brief Route one thing to the spawn or the list, or count it as dropped
 *
 * @param m map
 * @param cell cell
 * @param type type name
 * @return none
 */
static void handle_thing(tiled_map_t *m, Vector2 cell, const char *type) {
  if (strcmp(type, "player_start") == 0)
    m->spawn = cell, m->has_spawn = true;
  else if (m->thing_count < THING_MAX)
    store_thing(m, cell, type);
  else
    ++m->dropped;
}

/**
 * @brief Add one object from the things layer
 *
 * @param m map
 * @param j document
 * @param o object
 * @return none
 */
static void add_thing(tiled_map_t *m, const json_t *j, const json_node_t *o) {
  char type[THING_NAME];
  Vector2 p = position_of(j, o, m->tile);
  if (read_type(j, o, type, sizeof(type)))
    handle_thing(m, (Vector2){floorf(p.x), floorf(p.y)}, type);
  else
    ++m->dropped;
}

/**
 * @brief End point of a line, relative to the object's position
 *
 * @param at object position in cells
 * @param j document
 * @param point polyline point
 * @param tile tile size in pixels
 * @return point in cells
 */
static Vector2 line_point(Vector2 at, const json_t *j, const json_node_t *point,
                          float tile) {
  Vector2 p = position_of(j, point, tile);
  return (Vector2){at.x + p.x, at.y + p.y};
}

/**
 * @brief Build a line from a polyline object
 *
 * @param m map
 * @param j document
 * @param o object
 * @param p first polyline point
 * @return line
 */
static linedef_t read_line(const tiled_map_t *m, const json_t *j,
                           const json_node_t *o, const json_node_t *p) {
  Vector2 at = position_of(j, o, m->tile);
  return (linedef_t){
      line_point(at, j, p, m->tile), line_point(at, j, next_of(j, p), m->tile),
      (int)prop_num(j, o, "special", 0), (int)prop_num(j, o, "tag", 0)};
}

/**
 * @brief Add one object from the linedefs layer
 *
 * @param m map
 * @param j document
 * @param o polyline object with two points
 * @return none
 */
static void add_line(tiled_map_t *m, const json_t *j, const json_node_t *o) {
  const json_node_t *p = first_of(j, json_get(j, o, "polyline"));
  if (p && next_of(j, p) && m->line_count < LINEDEF_MAX)
    m->lines[m->line_count++] = read_line(m, j, o, p);
  else
    ++m->dropped;
}

// Function that adds one object to the map.
typedef void (*add_fn_t)(tiled_map_t *, const json_t *, const json_node_t *);

/**
 * @brief Hand every object of a layer to an add function
 *
 * @param m map
 * @param j document
 * @param layer object layer, or NULL
 * @param add function to call
 * @return none
 */
static void each_object(tiled_map_t *m, const json_t *j,
                        const json_node_t *layer, add_fn_t add) {
  const json_node_t *o = first_of(j, json_get(j, layer, "objects"));
  for (; o; o = next_of(j, o))
    add(m, j, o);
}

/**
 * @brief Whether every used cell has a definition
 *
 * @param m map
 * @return true when defined
 */
static bool defs_ok(const tiled_map_t *m) {
  for (int i = 0; i < m->width * m->height; ++i)
    if (m->cells[i] != 0 && !tiled_defined(m, m->cells[i]))
      return false;
  return true;
}

/**
 * @brief Read the three object layers
 *
 * @param m map
 * @param j document
 * @param layers layers array
 * @return none
 */
static void read_objects(tiled_map_t *m, const json_t *j,
                         const json_node_t *layers) {
  each_object(m, j, named_child(j, layers, "sector_defs"), add_def);
  each_object(m, j, named_child(j, layers, "things"), add_thing);
  each_object(m, j, named_child(j, layers, "linedefs"), add_line);
}

/**
 * @brief Check that the layers agree with each other
 *
 * @param m map with every layer read
 * @return TILED_OK, TILED_SECTOR or TILED_SPAWN
 */
static tiled_error_t check_content(const tiled_map_t *m) {
  if (!defs_ok(m))
    return TILED_SECTOR;
  return m->has_spawn ? TILED_OK : TILED_SPAWN;
}

/**
 * @brief Read every layer and check them
 *
 * @param m map with a checked header
 * @param j document
 * @param layers layers array
 * @return load result
 */
static tiled_error_t read_layers(tiled_map_t *m, const json_t *j,
                                 const json_node_t *layers) {
  if (!read_grids(m, j, layers))
    return TILED_LAYER;
  read_objects(m, j, layers);
  return check_content(m);
}

/**
 * @brief Read the header, then the layers when the header is good
 *
 * @param m map
 * @param j document
 * @param root root object
 * @return load result
 */
static tiled_error_t read_map(tiled_map_t *m, const json_t *j,
                              const json_node_t *root) {
  read_header(m, j, root);
  tiled_error_t e = check_header(m, j, root);
  return e == TILED_OK ? read_layers(m, j, json_get(j, root, "layers")) : e;
}

bool tiled_load(tiled_map_t *m, const char *json) {
  *m = (tiled_map_t){0};
  bool parsed = json_parse(&doc, json);
  m->error = parsed ? read_map(m, &doc, json_root(&doc)) : TILED_JSON;
  if (m->error != TILED_OK && m->error <= TILED_LAYER)
    m->width = 0, m->height = 0;
  return m->error == TILED_OK;
}

bool tiled_defined(const tiled_map_t *m, int id) {
  return id > 0 && id < DEF_MAX && m->defined[id];
}

const char *tiled_error_name(tiled_error_t e) {
  if ((int)e < 0 || e > TILED_SPAWN)
    return "?";
  return ERRORS[e];
}
