# Chapter 05 - Static and Dynamic

> **Before you start:** [Chapter 04 - The Toolbox](chapter-04-the-toolbox.md)
>
> **Goal:** Learn the difference between reading code at rest and watching it run, and when each one answers the question faster.
>
> **Files:** `target/kengine`

There are two ways to study a program, and good reversers use both. You can read it at
**rest** — open the file and study the code and data without running it. Or you can
watch it **run** — start the program and look at what it actually does, step by step.
This chapter is about the difference, and about picking the right one for the question
in front of you.

## Static: reading at rest

**Static analysis** is reading the program without running it. `nm`, `strings`, `otool`,
and Ghidra are static tools; so is lldb when you only disassemble. Nothing executes. You
are reading a map.

Static is best when the answer is **written down and does not move**. The clearest
example is a data table. kENGINE keeps its weapons in a constant array called `WEAPONS`,
built once and never changed:

- To learn every weapon's damage, you do not need to fire a shot. The numbers sit in the
  `__const` section (Chapter 03). You find the table by name and read it straight out of
  the file.
- Because it never changes, one reading is the whole truth. Running the game would tell
  you nothing more about it.

Static analysis sees **everything at once**, including code paths that almost never run.
Its weakness is that it shows what *could* happen, not what *did*. A value that is
computed while the game plays — the player's health right now — is not sitting in the
file for you to read. For that you need the other way.

## Dynamic: watching it run

**Dynamic analysis** is studying the program while it runs. A debugger like lldb is the
main dynamic tool: it stops the program at a point you pick and lets you read the real
registers and memory at that instant (Chapter 13).

Dynamic is best when the answer is a **moving value** or a **question of order**. The
clearest example is watching health fall. "How much damage does one hit do?" is hard to
answer from the file, because the amount is figured out at the moment of the hit from
the attacker, the skill level, and the weapon. But stop the program inside `player_hurt`
and the number is right there in a register — one real hit, one real value. Watching it
run also answers *which* code ran, in *what order*, and *how often* — things the resting
file cannot tell you.

Its weakness is the mirror of static's: a debugger only shows you the paths that
actually ran this time. A branch you never triggered, you never see.

## Which one wins

| the question | reach for |
| --- | --- |
| What values are in this fixed table? | static (read the file) |
| What message prints on failure? | static (`strings`) |
| What does one hit really subtract from health? | dynamic (break in `player_hurt`) |
| In what order do these functions call each other? | dynamic (a backtrace) |
| Could this input ever reach that code? | static first, confirm dynamically |

Most real work is a loop between the two. You read the code at rest to form a guess —
"this table sets damage, this function spends it" — then you run the program and watch
to confirm the guess is true in practice. Part 1 of this book is mostly static: you read
code and tables. Part 2 is mostly dynamic: you set breakpoints and watch values move.
You will swing between them for the rest of the course.

## Checkpoint

- You can define static and dynamic analysis and name a tool for each.
- You can give one question that static answers best (a fixed data table) and one that
  dynamic answers best (how far health falls on a hit).
- You can explain why most real reversing loops between reading at rest and watching it
  run.

---

Back: [Chapter 04 - The Toolbox](chapter-04-the-toolbox.md)  
Next: [Chapter 06 - Symbols and strip](chapter-06-symbols-and-strip.md)
