# Chapter 31 - Map Packs and Paths

> **Before you start:** [Chapter 30 - Forging a Demo](chapter-30-forging-a-demo.md)
>
> **Goal:** See how the game refuses a mod or pack that tries to escape its folder with a parent path, a symlink or a hard link.
>
> **Files:** `target/src/safepath.c`, `target/src/modcheck.c`, `target/src/mods.c`

A map pack or a mod is a folder of files the game loads instead of its own. That is
a door into the program, and an attacker who controls those files would like to read
or write somewhere outside the folder. kENGINE closes that door in `safepath.c`,
and checks the content of each replacement in `modcheck.c`. This chapter reads both
and quotes the exact words the game uses to refuse a file.

## A name that cannot escape

Before the game touches a mod file, `safepath_name` decides whether the name is even
allowed. Only plain characters pass, and no part of the path may be empty or begin
with a dot:

```c
static bool follows(char before, char c) {
  return plain(c) && (before != '/' || (c != '/' && c != '.'));
}
```

The header spells out what this rules out:

```text
Allowed are letters, digits, '_', '-', '.' and '/'. No part between two
slashes may be empty or begin with a dot. That excludes "/etc/passwd",
"../save", "C:\file" and hidden files.
```

A name with `..` in it begins a part with a dot, so `follows` returns false and the
whole name is rejected before any file is opened. A name that starts with `/` starts
with an empty first part and is rejected the same way. This is the first wall, and it
is pure text: it needs no disk access to say no.

## A link that leads out

A clean name is not enough, because a file inside the folder could still be a symlink
or a hard link that points somewhere else. `safepath.c` looks at the disk without
following links, using `lstat`:

```c
static found_t look(const char *path) {
  struct stat st;
  if (lstat(path, &st) != 0)
    return FOUND_NOTHING;
  if (S_ISDIR(st.st_mode))
    return FOUND_FOLDER;
  return S_ISREG(st.st_mode) && st.st_nlink == 1 ? FOUND_FILE : FOUND_LINK;
}
```

Two things here matter. `lstat` reports on the link itself, not on what it points at,
so a symlink shows up as a link and not as its target. And a real file is only
`FOUND_FILE` when `st_nlink == 1`: a hard link gives a file a second name and a link
count above one, so it is treated as `FOUND_LINK` too. A link of either kind becomes
`SAFE_LINK`, whose text is:

```text
is a link
```

`walk` applies `look` to every folder on the way to the file, not only the file
itself, so a link part-way down the path is caught as well. The other results carry
their own words from the `TEXT` table in `safepath.c`:

```text
"is fine", "is missing", "has a name that is not allowed",
"is a link", "is not the right kind"
```

## What a replacement is allowed to be

A file that passes `safepath` still has to fit the file it replaces. `modcheck.c`
checks that by kind. First the size:

```c
const char *modcheck_problem(const char *original, const char *path) {
  if (GetFileLength(path) > MOD_FILE_MAX)
    return "is larger than 4 megabytes";
  return check_kind(original, path);
}
```

Then, by the extension of the original file, a picture must match the original pixel
size, a sound must be short, and a map must pass the same check as the maps of a
pack. The exact refusals come straight from `modcheck.c`:

- a picture of the wrong size: `must be a PNG of W by H pixels` (with the real width
  and height filled in)
- a picture that will not load: `is a damaged picture`
- a sound over ten seconds: `is longer than 10 seconds`
- a sound that will not load: `is no sound in the OGG format`
- a file whose original the game does not replace: `is not used`

The picture size is read from the first bytes of the PNG header, without unpacking
the image, so a tiny file cannot pretend to be a huge one and fill memory.

## How a refusal is reported

`mods.c` ties the two together. When it takes a folder as a mod, or offers a file
from one, it runs the `safepath` and `modcheck` results through `refuse`, which
writes one line per rejected file:

```c
static void refuse(const char *mod, const char *file, const char *why) {
  if (notes != NULL)
    fprintf(notes, "mod %s: %s %s\n", mod, file, why);
}
```

So a hard link named `sound.ogg` in a mod called `loud` is reported as
`mod loud: sound.ogg is a link`, and a file that escapes with `..` never reaches
`modcheck` at all, because `safepath_name` turned the name away first.

## Checkpoint

- You can explain why `..`, a leading `/` and a hidden name are all rejected by
  `safepath_name` before any file is opened.
- You can say how `lstat` and the `st_nlink == 1` test catch both symlinks and hard
  links, and quote the text a link is refused with.
- You can list the replacement rules in `modcheck.c` and give the exact message each
  one prints.

---

Back: [Chapter 30 - Forging a Demo](chapter-30-forging-a-demo.md)  
Next: [Chapter 32 - What Signing Protects](chapter-32-what-signing-protects.md)
