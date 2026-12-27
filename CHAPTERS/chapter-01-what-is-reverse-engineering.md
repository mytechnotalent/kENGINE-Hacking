# Chapter 01 - What Reverse Engineering Is

> **Before you start:** [Chapter 00 - Setup](chapter-00-setup.md)
>
> **Goal:** Understand what it means to read a program that has already been compiled, and why doing it to your own code is the honest way to learn.
>
> **Files:** `docs/FACTS.txt`

A program you run is not the program its author wrote. The author wrote C: words,
names, and lines a person can read. A tool called a **compiler** turned that C into
**machine code** — long rows of numbers the processor runs and a person cannot read at
a glance. Reverse engineering is reading that machine code and working back to the
ideas behind it.

## Forward and backward

Normal programming goes one way. You write source code, the compiler builds it into a
program, and you run the program. Each step throws away something a person cared about.
Your variable names, your comments, the blank lines you added for yourself — the
processor does not need any of that, so the compiler drops most of it. What is left is
correct and fast and almost unreadable.

Reverse engineering goes the other way. You start with the built program and rebuild
the understanding: what does this function do, where does this number live, what has to
be true for this check to pass. You will almost never get the author's exact source
back. You get something better for learning — a clear picture of how the real machine
behaves.

## Why read your own program

This book reverses a program you built yourself: the kENGINE game from Chapter 00. That
is on purpose. When you read a stranger's program, every guess is a guess. You stop at a
function, decide "this probably lowers health," and you have no way to be sure.

When you read your **own** program, the source is right there in `target/src`. It is
your **answer key**. You can make a guess from the instructions, then open the C file
and find out at once whether you were right. That tight loop — guess, check, correct —
is how you build real skill fast. A reverser who has checked ten thousand guesses
against the truth reads a stranger's binary far better than one who only ever guessed.

So the source is not cheating. It is the teacher. The skill you are growing is reading
the *compiled* form; the C is how you grade yourself.

## The one and only target

This course touches exactly one program: your own build of kENGINE, on throwaway copies
you can delete and rebuild any time. That is the whole rule, and it is not only good
manners.

- You only ever study software you built and own.
- You work on a **copy**, never the real file, so nothing you do is permanent.
- The point is to *understand* the program and make its checks stronger, never to build
  a cheat to share, never to touch anyone else's software, and never to defeat anyone
  else's protection.

This is written for a university class. Keep every exercise on your own machine, on your
own build, and you stay on the right side of that line the whole way through.

## A first look

You already met the program. Look at it once more as an object, not a game:

```sh
file target/kengine
```

```text
kengine: Mach-O 64-bit executable arm64
```

That one line says a lot: it is a **Mach-O** file (the format macOS uses for programs —
Chapter 03), it is 64-bit, and it holds **arm64** instructions (the ones Chapter 02
reads). Now ask how many named pieces of code it still carries:

```sh
nm target/kengine | grep -c ' [tT] '
```

```text
3515
```

Each of those names is a function the compiler left a label for — a door with a sign on
it. On the machine where this book was made the count is 3515; yours may differ by a
little if you built a different version. Chapter 06 shows what those names buy you, and
what happens to this number when a program has them stripped away.

## Checkpoint

- You can explain, in your own words, what a compiler throws away and why that makes a
  program hard to read.
- You can say why reversing your own build — with the source as an answer key — is the
  honest, fast way to learn.
- You ran `file` and `nm ... | grep -c ' [tT] '` on your build and saw its type and its
  text-symbol count.

---

Back: [Chapter 00 - Setup](chapter-00-setup.md)  
Next: [Chapter 02 - From C to arm64](chapter-02-from-c-to-arm64.md)
