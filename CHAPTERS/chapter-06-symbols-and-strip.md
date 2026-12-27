# Chapter 06 - Symbols and strip

> **Before you start:** [Chapter 05 - Static and Dynamic](chapter-05-static-and-dynamic.md)
>
> **Goal:** See what a name gives you in a program, and what the strip tool takes away, by building the game with and without symbols.
>
> **Files:** `target/Makefile`, `target/src/`

A **symbol** is a name the compiler left in the program, pinned to an address. When you
set a breakpoint with `b player_hurt`, or when `nm` prints `_player_hurt`, you are using
a symbol. Symbols are the difference between reading a program with signposts and
reading one where every door is blank. This chapter shows what they give you, and what
the `strip` tool takes away.

## What a symbol gives you

A symbol ties a **name** to an **address**. With it you can:

- find a function by name — `nm target/kengine | grep player_hurt` (Chapter 04);
- break on it by name in lldb — `b player_hurt` (Chapter 13), with no address to look
  up;
- read a backtrace that says `player_hurt <- enemy_tick <- sim_tick` instead of a column
  of bare numbers.

Your own build is full of symbols because the compiler puts them there by default. Count
the ones that name code — the **text symbols**:

```sh
nm target/kengine | grep -c ' [tT] '
```

```text
3515
```

That is 3515 named functions. Every one is a signpost you can aim a tool at by name.

## What strip removes

`strip` is a tool that deletes symbols from a program. The code still runs exactly the
same — the processor never needed the names — but the signposts are gone. Programs are
often shipped stripped, to be a little smaller and a lot harder to read.

Never strip your real build; make a uniquely named copy so your clean program is safe.
`strip` also breaks the code signature, so you re-sign the copy afterward or macOS will
refuse to run it:

```sh
cd target
cp kengine ch06_symcopy
strip ch06_symcopy
codesign -f -s - ch06_symcopy
```

`strip` even warns you about the signature as it works:

```text
strip: warning: changes being made to the file will invalidate the code signature ...
```

Now count the text symbols again, on the stripped copy:

```sh
nm ch06_symcopy | grep -c ' [tT] '
```

```text
1
```

From 3515 down to 1. Almost every name is gone. (The few symbols `nm` still prints are
mostly `U` entries — **undefined** symbols, the names of system functions the program
borrows from the libraries in Chapter 03. Those have to stay, because the operating
system needs them to hook the program up at launch. The game's own names do not, so
`strip` throws them out.)

## Why this is the whole next lesson

Look at what you lost. On the clean build you find `player_hurt` by name in one line. On
the stripped copy that name does not exist — `nm ch06_symcopy | grep player_hurt` prints
nothing. The function is still in there, at the same address, doing the same work. You
have only lost the sign on its door.

This is the gap between reversing your own program and reversing a stranger's. A shipped
program usually looks like `ch06_symcopy`: all code, almost no names. Learning to find
`player_hurt` **without** its symbol — by its strings, by the tables it touches, by the
shape of its instructions — is what Chapter 12 is about. Your clean build is the answer
key that tells you when you found the right blank door.

Delete the copy when you are done; it was only for the count:

```sh
rm ch06_symcopy
```

## Checkpoint

- You can say what a symbol is and give two things it lets a tool do by name.
- You stripped a uniquely named copy, re-signed it, and watched the text-symbol count
  fall from 3515 to 1.
- You can explain why `strip` leaves `U` symbols behind, and why a stripped program is
  the normal starting point when the code is not yours.

---

Back: [Chapter 05 - Static and Dynamic](chapter-05-static-and-dynamic.md)  
Next: [Chapter 07 - Opening the Program in Ghidra](chapter-07-opening-in-ghidra.md)
