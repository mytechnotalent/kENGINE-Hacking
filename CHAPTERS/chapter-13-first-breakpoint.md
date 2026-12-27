# Chapter 13 - Your First Breakpoint

> **Before you start:** [Chapter 12 - Reading Without Symbols](chapter-12-reading-without-symbols.md)
>
> **Goal:** Stop the game inside player_hurt, read the arguments, and follow the call that lowers health.
>
> **Files:** `target/src/player.c`, `lldb/hurt.lldb`

You have read the program at rest. Now you watch it run. A debugger stops the
program at a line you choose and lets you read its registers and memory. This
chapter stops the game the moment the player is hit.

## Sign a study copy first

macOS will not let a debugger attach to a program unless it is signed. An ad-hoc
signature (a seal with no name) is enough, and costs nothing:

```sh
cd target
cp kengine study
codesign -f -s - study
```

Work on `study`, never on the real `kengine`, so you always have a clean copy.

## Stop at player_hurt

`player_hurt` runs every time the player takes damage. Set a breakpoint on it by
**name** — no address needed — and run the self-check:

```sh
lldb ./study
(lldb) breakpoint set --name player_hurt
(lldb) run --check
```

The program stops at the first hit. On the machine where this book was made:

```text
Breakpoint 1: where = study`player_hurt, address = 0x000000010000a56c
Process stopped
* thread #1, stop reason = breakpoint 1.1
    frame #0: 0x000000010000a56c study`player_hurt
```

## Read the arguments

`player_hurt(sim_t *s, float damage)`. The first argument is in `x0`, the
`float damage` in `s0`:

```text
(lldb) register read x0 s0
      x0 = 0x00000001002970a4  study`sim
      s0 = 6
```

So this hit does **6** damage, and `x0` points at the global `sim` — the whole
game state. (lldb even names it, because this copy still has symbols.)

## Where did the hit come from?

`bt` ("backtrace") prints the chain of calls that led here:

```text
(lldb) bt 4
  * frame #0: player_hurt
    frame #1: enemy_tick + 1188
    frame #2: sim_tick + 444
    frame #3: selfcheck_play + 208
```

Read it bottom to top: the self-check's bot (`selfcheck_play`) advanced the
simulation one step (`sim_tick`), which updated an enemy (`enemy_tick`), which hurt
the player. You have just watched an enemy land an attack, from the outside.

## See the function

```text
(lldb) disassemble --name player_hurt
```

shows the same instructions you read in Chapter 02, with an arrow at the line the
program is stopped on.

## Move on

- `continue` runs to the next hit.
- `kill` stops the program; `quit` leaves lldb.

The ready-made script `lldb/hurt.lldb` sets this breakpoint for you:

```sh
lldb -s ../lldb/hurt.lldb ./study
(lldb) run --check
```

## Checkpoint

- You signed a study copy and attached lldb to it.
- You stopped at `player_hurt` by name and read `damage` from `s0`.
- You read the backtrace and named the four functions that led to the hit.

---

Back: [Chapter 12 - Reading Without Symbols](chapter-12-reading-without-symbols.md)  
Next: [Chapter 14 - Watching Memory Change](chapter-14-watching-memory.md)
