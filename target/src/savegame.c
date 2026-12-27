/**
 * @file savegame.c
 * @brief Save slots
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

#include "savegame.h"
#include "codec.h"
#include "paths.h"
#include "migrate.h"
#include "raylib.h"
#include "sane.h"
#include <stdio.h>
#include <string.h>

// Reason for files that are cut off, changed, or no saves at all.
#define DAMAGED "This save is damaged"
// Number of chunks in a file.
#define CHUNKS 5

/**
 * @brief Everything one file describes
 */
typedef struct {
  flow_t flow;            // Run.
  sim_t sim;              // Level in play.
  uint32_t map;           // Checksum of the map file, 0 when nobody knows.
  char campaign[SAVE_ID]; // Short name of the campaign.
} game_t;

// Function that transfers the content of one chunk.
typedef void (*chunk_fn)(codec_t *c, game_t *g);

// Game while it is written or read.
static game_t work;
// File content.
static uint8_t bytes[SAVE_MAX];
// Why the last file was refused, NULL when it was not.
static const char *problem;

/**
 * @brief Transfer weapons, ammunition and keys
 *
 * @param c codec
 * @param p player
 * @return none
 */
static void io_belongings(codec_t *c, player_t *p) {
  codec_int(c, &p->weapon);
  for (int i = 0; i < WEAPON_COUNT; ++i)
    codec_bool(c, &p->owned[i]);
  for (int i = 0; i < 3; ++i)
    codec_int(c, &p->ammo[i]), codec_bool(c, &p->keys[i]);
}

/**
 * @brief Transfer a player
 *
 * @param c codec
 * @param p player
 * @return none
 */
static void io_player(codec_t *c, player_t *p) {
  codec_float(c, &p->pos.x), codec_float(c, &p->pos.y), codec_float(c, &p->z);
  codec_float(c, &p->vz), codec_float(c, &p->yaw), codec_float(c, &p->pitch);
  codec_float(c, &p->health.hp), codec_float(c, &p->health.armor);
  codec_float(c, &p->health.absorb), codec_float(c, &p->cooldown);
  io_belongings(c, p);
}

/**
 * @brief Transfer counters
 *
 * @param c codec
 * @param t counters
 * @return none
 */
static void io_tally(codec_t *c, tally_t *t) {
  codec_int(c, &t->kills), codec_int(c, &t->enemies);
  codec_int(c, &t->items), codec_int(c, &t->item_total);
  codec_int(c, &t->secrets), codec_int(c, &t->secret_total);
  codec_int(c, &t->score);
}

/**
 * @brief PLYR: the player now and the player carried into the level
 *
 * @param c codec
 * @param g game
 * @return none
 */
static void io_plyr(codec_t *c, game_t *g) {
  io_player(c, &g->sim.player);
  codec_bool(c, &g->flow.carrying);
  io_player(c, &g->flow.carry);
}

/**
 * @brief Transfer the walking field, so enemies keep their way
 *
 * Steps are stored plus one, which turns "no way" from -1 into 0.
 *
 * @param c codec
 * @param f field
 * @return none
 */
static void io_nav(codec_t *c, field_t *f) {
  for (int i = 0; i < PATH_MAX; ++i) {
    uint16_t steps = (uint16_t)(f->dist[i] + 1);
    codec_u16(c, &steps);
    f->dist[i] = (int)steps - 1;
  }
}

/**
 * @brief Transfer the name of the campaign, two letters at a time
 *
 * @param c codec
 * @param id name, zeros behind it
 * @return none
 */
static void io_id(codec_t *c, char id[SAVE_ID]) {
  for (int i = 0; i < SAVE_ID; i += 2) {
    uint16_t pair = (uint16_t)((uint8_t)id[i] | (uint8_t)id[i + 1] << 8);
    codec_u16(c, &pair);
    id[i] = (char)(pair & 0xFF), id[i + 1] = (char)(pair >> 8);
  }
}

/**
 * @brief WRLD: level, difficulty, time, chance, found secrets and the map
 *
 * @param c codec
 * @param g game
 * @return none
 */
static void io_wrld(codec_t *c, game_t *g) {
  codec_int(c, &g->flow.level), codec_int(c, &g->flow.skill);
  codec_int(c, &g->sim.tick), codec_u32(c, &g->sim.rng.state);
  for (int i = 0; i < LINEDEF_MAX; ++i)
    codec_bool(c, &g->sim.found[i]);
  io_nav(c, &g->sim.nav), codec_u32(c, &g->map), io_id(c, g->campaign);
}

/**
 * @brief Transfer the movement of one sector
 *
 * @param c codec
 * @param m mover
 * @return none
 */
static void io_mover(codec_t *c, mover_t *m) {
  int state = (int)m->state;
  codec_int(c, &state), m->state = (move_t)state;
  codec_bool(c, &m->lift);
  codec_float(c, &m->goal), codec_float(c, &m->wait);
}

/**
 * @brief SECT: heights and movement of every sector
 *
 * @param c codec
 * @param g game
 * @return none
 */
static void io_sect(codec_t *c, game_t *g) {
  for (int i = 0; i < DEF_MAX; ++i) {
    codec_float(c, &g->sim.level.live[i].floor);
    codec_float(c, &g->sim.level.live[i].ceil);
    io_mover(c, &g->sim.level.movers[i]);
  }
}

/**
 * @brief Transfer a direction or speed
 *
 * @param c codec
 * @param v vector
 * @return none
 */
static void io_vector(codec_t *c, Vector3 *v) {
  codec_float(c, &v->x), codec_float(c, &v->y), codec_float(c, &v->z);
}

/**
 * @brief Transfer one enemy, item or projectile
 *
 * @param c codec
 * @param e thing
 * @return none
 */
static void io_ent(codec_t *c, ent_t *e) {
  int kind = (int)e->kind;
  codec_int(c, &kind), e->kind = (kind_t)kind;
  codec_float(c, &e->pos.x), codec_float(c, &e->pos.y), codec_float(c, &e->z);
  io_vector(c, &e->vel), codec_float(c, &e->hp), codec_float(c, &e->damage);
  codec_float(c, &e->timer), codec_float(c, &e->wind), codec_float(c, &e->hurt);
  codec_bool(c, &e->awake), codec_bool(c, &e->dead);
}

/**
 * @brief ENTS: every enemy, item and projectile
 *
 * @param c codec
 * @param g game
 * @return none
 */
static void io_ents(codec_t *c, game_t *g) {
  for (int i = 0; i < ENT_MAX; ++i)
    io_ent(c, &g->sim.ents[i]);
}

/**
 * @brief STAT: level counters and totals of the run
 *
 * @param c codec
 * @param g game
 * @return none
 */
static void io_stat(codec_t *c, game_t *g) {
  io_tally(c, &g->sim.tally);
  io_tally(c, &g->flow.total);
  codec_int(c, &g->flow.ticks);
}

// Chunk names and their functions, in file order.
static const char NAMES[CHUNKS][5] = {"PLYR", "WRLD", "SECT", "ENTS", "STAT"};
static const chunk_fn FUNCS[CHUNKS] = {io_plyr, io_wrld, io_sect, io_ents,
                                       io_stat};

/**
 * @brief Transfer four letters and check them when reading
 *
 * @param c codec
 * @param name expected letters
 * @return none
 */
static void io_name(codec_t *c, const char *name) {
  uint32_t want = 0;
  for (int i = 0; i < 4; ++i)
    want |= (uint32_t)(unsigned char)name[i] << (8 * i);
  uint32_t got = want;
  codec_u32(c, &got);
  c->ok = c->ok && got == want;
}

/**
 * @brief Transfer the header: magic, version, flags and chunk count
 *
 * @param c codec
 * @return none
 */
static void io_header(codec_t *c) {
  uint16_t version = SAVE_VERSION, flags = 0;
  uint32_t count = CHUNKS;
  io_name(c, "KENG");
  codec_u16(c, &version), codec_u16(c, &flags), codec_u32(c, &count);
  c->ok = c->ok && version == SAVE_VERSION && count == CHUNKS;
}

/**
 * @brief Fill in the size of a chunk, or compare it when reading
 *
 * @param c codec after the content
 * @param mark codec at the size field
 * @param size size found in the file, used when reading
 * @return none
 */
static void close_chunk(codec_t *c, codec_t *mark, uint32_t size) {
  uint32_t used = (uint32_t)(c->pos - mark->pos - 4);
  if (c->writing)
    codec_u32(mark, &used);
  else
    c->ok = c->ok && used == size;
}

/**
 * @brief Transfer one chunk: name, size and content
 *
 * The size is written as 0 first and filled in when the content is known.
 *
 * @param c codec
 * @param g game
 * @param i chunk number
 * @return none
 */
static void io_chunk(codec_t *c, game_t *g, int i) {
  io_name(c, NAMES[i]);
  codec_t mark = *c;
  uint32_t size = 0;
  codec_u32(c, &size), FUNCS[i](c, g);
  close_chunk(c, &mark, size);
}

/**
 * @brief Transfer a whole file without its checksum
 *
 * @param g game
 * @param size bytes that may be used
 * @param writing direction
 * @return bytes used, 0 on failure
 */
static size_t io_game(game_t *g, size_t size, bool writing) {
  codec_t c = {bytes, size, 0, writing, true};
  io_header(&c);
  for (int i = 0; i < CHUNKS; ++i)
    io_chunk(&c, g, i);
  return c.ok ? c.pos : 0;
}

/**
 * @brief Write the buffer to a new file and put it in place of the old one
 *
 * @param path file
 * @param size bytes to write
 * @return true on success
 */
static bool store(const char *path, size_t size) {
  const char *temp = TextFormat("%s.tmp", path);
  FILE *f = path[0] != '\0' ? fopen(temp, "wb") : NULL;
  if (f == NULL)
    return false;
  bool ok = fwrite(bytes, 1, size, f) == size;
  return fclose(f) == 0 && ok && paths_replace(temp, path);
}

/**
 * @brief Write the work game into a file
 *
 * @param path file
 * @return true on success
 */
static bool write_work(const char *path) {
  size_t n = io_game(&work, SAVE_MAX - 4, true);
  codec_t end = {bytes, SAVE_MAX, n, true, n > 0};
  uint32_t crc = codec_crc(bytes, n);
  codec_u32(&end, &crc);
  return end.ok && store(path, end.pos);
}

bool save_write(const char *path, const flow_t *f, const sim_t *s) {
  memset(work.campaign, 0, SAVE_ID);
  snprintf(work.campaign, SAVE_ID, "%s", campaign_now()->id);
  work.flow = *f, work.sim = *s, work.map = flow_map_sum(f);
  return write_work(path);
}

uint32_t save_sum(const sim_t *s) {
  memset(&work, 0, sizeof(work)), work.sim = *s;
  return codec_crc(bytes, io_game(&work, SAVE_MAX - 4, true));
}

/**
 * @brief Read a file into the buffer
 *
 * @param path file
 * @return bytes read, 0 when missing
 */
static size_t slurp(const char *path) {
  FILE *f = fopen(path, "rb");
  if (f == NULL)
    return 0;
  size_t n = fread(bytes, 1, SAVE_MAX, f);
  return fclose(f) == 0 ? n : 0;
}

/**
 * @brief Read a file and check its checksum
 *
 * @param path file
 * @return bytes before the checksum, 0 when missing or damaged
 */
static size_t fetch(const char *path) {
  size_t n = slurp(path);
  codec_t end = {bytes, n, n - 4, false, n > 4};
  uint32_t crc = 0;
  codec_u32(&end, &crc);
  return end.ok && crc == codec_crc(bytes, n - 4) ? n - 4 : 0;
}

/**
 * @brief Ask whether the work game can be played
 *
 * @param none
 * @return NULL when nothing is impossible, otherwise the reason
 */
static const char *judge(void) {
  const flow_t *f = &work.flow;
  bool ok = f->skill >= 0 && f->skill <= 2 && f->ticks >= 0 &&
            (!f->carrying || sane_player(&f->carry));
  return ok && !sane_level(&work.sim) ? NULL
                                      : "This save cannot come from the game";
}

/**
 * @brief Whether a save belongs to the map that is installed
 *
 * The map may have changed since. Then doors, walls and things may not be
 * where the save expects them. A save of version 1 does not know its map.
 *
 * @param none
 * @return true when both are the same, or nobody knows
 */
static bool same_map(void) {
  return work.map == 0 || (work.map == flow_map_sum(&work.flow) &&
                           strcmp(work.campaign, campaign_now()->id) == 0);
}

/**
 * @brief Load the map of the work game, and put what moves into it
 *
 * @param n bytes before the checksum
 * @return true when both worked
 */
static bool fill_level(size_t n) {
  return flow_enter(&work.flow, &work.sim) && io_game(&work, n, false) == n;
}

/**
 * @brief Decode the buffer into the work game
 *
 * The first pass finds the level number, then the map is loaded, and the
 * second pass puts everything that moves into it.
 *
 * @param n bytes before the checksum
 * @return NULL when the game can be played, otherwise the reason
 */
static const char *decode(size_t n) {
  memset(&work, 0, sizeof(work));
  if (io_game(&work, n, false) != n || work.campaign[SAVE_ID - 1] != '\0')
    return DAMAGED;
  if (!same_map())
    return "The map of this save was changed";
  return fill_level(n) ? judge() : "The level of this save is missing";
}

/**
 * @brief Convert the file in memory and read it
 *
 * @param b file without its checksum
 * @return NULL when the work game is ready, otherwise the reason
 */
static const char *read_blob(blob_t *b) {
  if (migrate_version(b) > SAVE_VERSION)
    return "This save is from a newer game";
  return migrate_save(b) ? decode(b->size) : DAMAGED;
}

/**
 * @brief Read a file into the work game
 *
 * @param path file
 * @param version receives the version of the file
 * @return NULL when the work game is ready, otherwise the reason
 */
static const char *read_work(const char *path, int *version) {
  blob_t b = {bytes, fetch(path), SAVE_MAX - 4};
  *version = migrate_version(&b);
  return FileExists(path) ? read_blob(&b) : "This slot is empty";
}

/**
 * @brief Copy a file, unless the copy exists already
 *
 * @param from file
 * @param to name of the copy
 * @return true when there is a new and complete copy
 */
static bool keep_copy(const char *from, const char *to) {
  int size = 0;
  unsigned char *data = FileExists(to) ? NULL : LoadFileData(from, &size);
  const char *temp = TextFormat("%s.tmp", to);
  bool ok =
      data != NULL && SaveFileData(temp, data, size) && paths_replace(temp, to);
  return UnloadFileData(data), ok;
}

/**
 * @brief Write an old save again in the new format, and keep the old file
 *
 * When the old file cannot be kept, nothing is written. The game goes on, and
 * the file is converted again next time.
 *
 * @param path file that was read into the work game
 * @param version its version
 * @return none
 */
static void renew(const char *path, int version) {
  if (version == SAVE_VERSION ||
      !keep_copy(path, TextFormat("%s.v%d", path, version)))
    return;
  work.map = flow_map_sum(&work.flow);
  snprintf(work.campaign, SAVE_ID, "%s", campaign_now()->id);
  write_work(path);
}

bool save_read(const char *path, flow_t *f, sim_t *s) {
  int version;
  problem = read_work(path, &version);
  if (problem == NULL)
    *f = work.flow, *s = work.sim, renew(path, version);
  return problem == NULL;
}

const char *save_problem(void) { return problem ? problem : ""; }

const char *save_path(int slot) {
  static char path[64];
  const char *id = campaign_now()->id, *dash = id[0] != '\0' ? "-" : "";
  snprintf(path, sizeof(path), "%s%sslot%d.sav", id, dash, slot + 1);
  return path;
}
