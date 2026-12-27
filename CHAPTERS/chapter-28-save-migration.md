# Chapter 28 - Save Migration

> **Before you start:** [Chapter 27 - Passing Every Rule](chapter-27-passing-every-rule.md)
>
> **Goal:** Read migrate.c and see how a version-1 file becomes a version-2 file on load, and what a changed version field can and cannot do.
>
> **Files:** `target/src/migrate.c`, `target/src/migrate.h`

A save file carries a version number in its header, byte 4. The game is on version
2, but it can still read a file written by version 1. This chapter reads
`migrate.c` and follows how a version-1 file becomes a version-2 file in memory,
before any of the loading from Chapter 24 happens. It also shows why a forged
version number cannot do much harm.

## The version lives in the header

`migrate_version` reads the two bytes at offset 4, the same `version` field from
Chapter 22:

```c
int migrate_version(const blob_t *b) {
  if (b->size < FIRST_CHUNK)
    return 0;
  return b->data[VERSION_AT] | b->data[VERSION_AT + 1] << 8;
}
```

A file too short to have a header returns 0. That 0 matters later: it is a version
no step knows, so such a file is refused rather than converted.

## One step at a time

`migrate_chain` is the engine of migration. It takes a list of steps, where step 0
turns version 1 into 2, step 1 turns 2 into 3, and so on. It applies each step in
turn until the file reaches the newest version:

```c
bool migrate_chain(blob_t *b, const migrate_fn *steps, int count) {
  int version = migrate_version(b);
  bool ok = version >= 1 && version <= count + 1;
  for (; ok && version <= count; ++version)
    ok = steps[version - 1](b) && migrate_version(b) == version + 1;
  return ok;
}
```

Read the first check closely. The version must be at least 1 and at most
`count + 1`, where `count + 1` is the newest version the game knows. Today the game
has one step, so `count` is 1 and the only versions it will touch are 1 and 2. A
file already at the newest version skips the loop and is left alone. After each
step, the chain checks that the step really did stamp the next version, so a step
that forgets to advance the file stops the whole chain.

## What the one step does

There is a single step, `from_1_to_2`. Version 1 did not record which map a save
belonged to, so version 2 added a map checksum and a campaign name to the `WRLD`
chunk. The step finds that chunk and grows it by a fixed number of zero bytes:

```c
static bool from_1_to_2(blob_t *b) {
  size_t at = find_chunk(b, "WRLD");
  if (at == 0 || !grow_chunk(b, at, MIGRATE_WRLD))
    return false;
  return migrate_stamp(b, 2), true;
}
```

`MIGRATE_WRLD` is 28 bytes. The new bytes are all zero, and `grow_chunk` refuses to
act if there is no room for them. Zero for the map checksum means "nobody knows
which map," which the loader in Chapter 24 treats as a save it can trust about its
map (`same_map` returns true when the stored map is 0). The step then stamps the
version field to 2 and returns.

## Why a changed version cannot do arbitrary harm

Suppose a forger edits the version byte. There are only a few things that can
happen, and all of them are bounded:

- **Set it to 2 (the real version).** The chain skips the loop. The file is read
  as-is, and the sanity rules from Chapter 26 still judge every value.
- **Set it to 1.** The chain runs `from_1_to_2`, which only appends zero bytes to
  one chunk and re-stamps the version. No value is trusted because of the version;
  the converted file still goes through the full decode and the sanity rules.
- **Set it to 3 or higher.** `read_blob` in `savegame.c` checks
  `migrate_version(b) > SAVE_VERSION` first and refuses with "This save is from a
  newer game." No step runs.
- **Set it to 0** (or make the file too short to have a version). `migrate_chain`
  sees a version below 1 and returns false, so the file is treated as damaged.

A migration step is a small, fixed transform that grows a known chunk by zeros and
advances the version by one. It cannot run code of the attacker choosing, it cannot
read outside its own buffer, and it cannot grant a value the sanity rules would
reject. The version field chooses which of a handful of known, bounded paths the
file takes, and nothing more.

## Checkpoint

- You can read the version of a save from its header and say what version 0 means.
- You can explain how `migrate_chain` steps a file forward one version at a time and
  stops when a step fails to advance it.
- You can name the four outcomes of editing the version byte and say why each one is
  safe.

---

Back: [Chapter 27 - Passing Every Rule](chapter-27-passing-every-rule.md)  
Next: [Chapter 29 - The Demo Format](chapter-29-the-demo-format.md)
