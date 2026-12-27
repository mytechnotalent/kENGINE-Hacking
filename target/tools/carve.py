#!/usr/bin/env python3
"""Turn text plans into Tiled maps.

Usage: python3 tools/carve.py tools/annex.txt assets/packs/annex

  #        wall                  P        start of the player
  . , : ;  floor at 0, 0.5, 1 and 1.5 units
  D        door                  1 2 3    red, blue and yellow door
  Z        door that looks like a wall, for secrets
  =        lift from 0 to 1.5    X        exit
  ?        line that counts a secret

Every other letter is a thing. It stands on the floor to its left.
"""

import json
import pathlib
import re
import sys

TILE = 128
HEIGHTS = {".": (0, 3), ",": (0.5, 3.5), ":": (1, 4), ";": (1.5, 4.5)}
THINGS = {
    "P": "player_start", "g": "enemy_grunt", "h": "enemy_hound",
    "i": "enemy_imp", "G": "enemy_gunner", "+": "item_health",
    "a": "item_armor", "n": "item_bullets", "s": "item_shells",
    "r": "item_rockets", "S": "item_shotgun", "R": "key_red",
    "U": "key_blue", "Y": "key_yellow",
}
# Letter: heights at rest, what its lines do, picture on the wall.
MOVERS = {
    "D": ((0, 0), 1, 13), "1": ((0, 0), 4, 14), "2": ((0, 0), 5, 15),
    "3": ((0, 0), 6, 16), "Z": ((0, 0), 1, None), "=": ((1.5, 4.5), 2, None),
}
LINES = {"X": ("exit", 3), "?": ("secret", 7)}
SIDES = [(-1, 0, 0, 0, 0, 1), (1, 0, 1, 0, 1, 1), (0, -1, 0, 0, 1, 0),
         (0, 1, 0, 1, 1, 1)]


class Carver:
    """Builds one map from the rows of its plan."""

    def __init__(self, rows, tiles):
        self.rows, self.w, self.h = rows, len(rows[0]), len(rows)
        if any(len(row) != self.w for row in rows):
            sys.exit(f"rows of different length: {rows[0]}")
        n = self.w * self.h
        self.cells, self.walls = [0] * n, [tiles[0]] * n
        self.floors, self.ceilings = [tiles[1]] * n, [tiles[2]] * n
        self.sectors, self.defs, self.things, self.lines = {}, [], [], []
        self.objects = 0
        for i in range(n):
            self.cell(i % self.w, i // self.w)

    def at(self, x, y):
        """Letter of a cell, a wall outside."""
        inside = 0 <= x < self.w and 0 <= y < self.h
        return self.rows[y][x] if inside else "#"

    def sector(self, key, heights, tag):
        """Number of a sector, made when it is new."""
        if key not in self.sectors:
            self.sectors[key] = len(self.sectors) + 1
            self.defs.append(self.thing("sector", len(self.defs) + 0.5, -0.5, {
                "id": self.sectors[key], "floor": float(heights[0]),
                "ceil": float(heights[1]), "tag": tag}))
        return self.sectors[key]

    def cell(self, x, y):
        """Carve one cell."""
        c, i = self.at(x, y), y * self.w + x
        if c == "#":
            return
        if c in MOVERS:
            return self.mover(c, x, y)
        floor = c
        while floor in THINGS:
            x, floor = x - 1, self.at(x - 1, y)
        floor = floor if floor in HEIGHTS else "."
        self.cells[i] = self.sector(floor, HEIGHTS[floor], 0)
        x = i % self.w
        if c in THINGS:
            self.things.append(self.thing(THINGS[c], x + 0.5, y + 0.5))
        elif c in LINES:
            self.cross(c, x, y)

    def mover(self, c, x, y):
        """A door or a lift, with a line on every open side."""
        heights, special, picture = MOVERS[c]
        tag, i = 1 + sum(k[0] in MOVERS for k in self.sectors), y * self.w + x
        self.cells[i] = self.sector((c, x, y), heights, tag)
        self.walls[i] = picture or self.walls[i]
        for dx, dy, *line in SIDES:
            if self.at(x + dx, y + dy) != "#":
                self.line("lift" if c == "=" else "door", special, tag, x, y, line)

    def cross(self, c, x, y):
        """A line through the middle of a cell, from wall to wall."""
        name, special = LINES[c]
        across = self.at(x - 1, y) == "#" and self.at(x + 1, y) == "#"
        self.line(name, special, 0, x, y,
                  (0, 0.5, 1, 0.5) if across else (0.5, 0, 0.5, 1))
        if c == "X":
            self.floors[y * self.w + x] = 13

    def thing(self, kind, x, y, values=None):
        """One object of Tiled."""
        self.objects += 1
        o = {"height": 0, "id": self.objects, "name": kind, "point": True,
             "rotation": 0, "type": kind, "visible": True, "width": 0,
             "x": x * TILE, "y": y * TILE}
        if values:
            o["properties"] = [
                {"name": k, "type": type(v).__name__, "value": v}
                for k, v in values.items()]
        return o

    def line(self, name, special, tag, x, y, ends):
        """One line with two ends, seen from the corner of the cell."""
        ax, ay, bx, by = ends
        o = self.thing(name, x + ax, y + ay, {"special": special, "tag": tag})
        o["type"] = ""
        del o["point"]
        o["polyline"] = [{"x": 0, "y": 0},
                         {"x": (bx - ax) * TILE, "y": (by - ay) * TILE}]
        self.lines.append(o)

    def layers(self):
        """The four layers of cells and the three of objects."""
        grids = {"sectors": self.cells, "walls": self.walls,
                 "floors": self.floors, "ceilings": self.ceilings}
        for name, data in grids.items():
            yield {"data": data, "height": self.h, "name": name, "opacity": 1,
                   "type": "tilelayer", "visible": True, "width": self.w,
                   "x": 0, "y": 0}
        groups = {"sector_defs": self.defs, "things": self.things,
                  "linedefs": self.lines}
        for name, objects in groups.items():
            yield {"draworder": "topdown", "name": name, "objects": objects,
                   "opacity": 1, "type": "objectgroup", "visible": True,
                   "x": 0, "y": 0}

    def document(self):
        """The whole map as Tiled 1.11 writes it."""
        layers = [dict(l, id=i + 1) for i, l in enumerate(self.layers())]
        tiles = {"columns": 4, "firstgid": 1, "image": "../../tiles.png",
                 "imageheight": 512, "imagewidth": 512, "margin": 0,
                 "name": "tiles", "spacing": 0, "tilecount": 16,
                 "tileheight": TILE, "tilewidth": TILE}
        return {
            "compressionlevel": -1, "height": self.h, "infinite": False,
            "layers": layers, "nextlayerid": 8,
            "nextobjectid": self.objects + 1, "orientation": "orthogonal",
            "properties": [
                {"name": "schema_version", "type": "int", "value": 1}],
            "renderorder": "right-down", "tiledversion": "1.11.0",
            "tileheight": TILE, "tilesets": [tiles], "tilewidth": TILE,
            "type": "map", "version": "1.10", "width": self.w}


def tidy(text, width):
    """Put each layer of cells into rows as wide as the map."""

    def rows(match):
        v = re.findall(r"\d+", match.group(1))
        lines = [",".join(v[i : i + width]) for i in range(0, len(v), width)]
        return '"data": [\n    ' + ",\n    ".join(lines) + "\n   ]"

    return re.sub(r'"data": \[([\d,\s]+)\]', rows, text)


def plans(text):
    """Every plan of a file as (name, tiles, rows)."""
    for block in re.split(r"^map ", text, flags=re.M)[1:]:
        head, *rows = block.strip().splitlines()
        name, _, wall, _, floor, _, ceiling = head.split()
        yield name, (int(wall), int(floor), int(ceiling)), rows


def main():
    """Write every map of a file of plans into a folder."""
    if len(sys.argv) != 3:
        sys.exit(__doc__)
    folder = pathlib.Path(sys.argv[2])
    folder.mkdir(parents=True, exist_ok=True)
    for name, tiles, rows in plans(pathlib.Path(sys.argv[1]).read_text()):
        carver = Carver(rows, tiles)
        text = tidy(json.dumps(carver.document(), indent=1), carver.w)
        (folder / name).write_text(text + "\n")
        print(f"{folder / name}: {carver.w} by {carver.h} cells")


if __name__ == "__main__":
    main()
