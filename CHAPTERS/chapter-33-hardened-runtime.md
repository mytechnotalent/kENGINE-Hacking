# Chapter 33 - Hardened Runtime

> **Before you start:** [Chapter 32 - What Signing Protects](chapter-32-what-signing-protects.md)
>
> **Goal:** Turn on the hardened runtime on a copy and see it block the debugger, and learn what that costs a developer.
>
> **Files:** `target/kengine`

A signature proves a program was not changed. The **hardened runtime** is a
different switch in the same seal: it tells the system to refuse debuggers and code
injection while the program runs. This chapter turns it on for a copy and watches it
block `lldb`, then weighs what that costs the person who builds the program.

## Two copies, two seals

Make two sealed copies. One plain ad-hoc, one with the hardened runtime added:

```sh
cd target
cp kengine study_adhoc
cp kengine study_hard
codesign -f -s - study_adhoc
codesign -f -s - --options runtime study_hard
```

You can see the difference in the seal itself. `codesign -dv` prints the flags:

```sh
codesign -dv study_adhoc 2>&1 | grep -i flags
codesign -dv study_hard  2>&1 | grep -i flags
```

```text
CodeDirectory v=20400 size=3181 flags=0x2(adhoc) hashes=93+2 location=embedded
CodeDirectory v=20500 size=3188 flags=0x10002(adhoc,runtime) hashes=93+2 location=embedded
```

The `runtime` word in the second line is the hardened runtime. That one flag is the
whole difference.

## The debugger on the ad-hoc copy

From Chapter 13 you know how to stop the game inside `player_hurt`. On the ad-hoc
copy it still works — the debugger attaches:

```sh
lldb -o "breakpoint set --name player_hurt" -o "run --check" ./study_adhoc
```

```text
Breakpoint 1: where = study_adhoc`player_hurt, address = 0x000000010000a56c
...
Process stopped
* thread #1, stop reason = breakpoint 1.1
    frame #0: 0x000000010000a56c study_adhoc`player_hurt
```

## The debugger on the hardened copy

Run the same commands on `study_hard`:

```sh
lldb -o "breakpoint set --name player_hurt" -o "run --check" ./study_hard
```

```text
error: process exited with status -1 (attach failed (Not allowed to attach to
process.  Look in the console messages (Console.app), near the debugserver
entries, when the attach failed.  The subsystem that denied the attach permission
will likely have logged an informative message about why it was denied.))
```

The breakpoint was set, but the program never ran. The hardened runtime told the
kernel not to let a debugger attach, so `lldb` could not read it, stop it, or step
through it.

## What the hardened runtime costs a developer

The hardened runtime is required for Apple **notarization** — the check a program
passes to run on other people's Macs without a scary warning. So a developer who
ships a Mac program turns it on. But it is not free:

- **You cannot attach a debugger** to the shipped build, as you just saw. To debug,
  you use an un-hardened build, or add the `get-task-allow` entitlement to a special
  test build.
- **It blocks code injection** and most `DYLD_*` environment overrides — the tricks
  used to load extra code into a running program.
- **It needs explicit entitlements** to allow things like just-in-time compiled
  code, writable-and-executable memory, or loading third-party libraries.

The trade is plain: the released program is harder to inspect and extend — by you
and by anyone else. You give up easy debugging of the shipped build in exchange for
a higher wall against tampering and injection.

## Checkpoint

- You signed one copy ad-hoc and one with `--options runtime`, and told them apart
  by their `codesign` flags (`0x2` versus `0x10002`).
- You attached `lldb` to the ad-hoc copy and stopped at `player_hurt`.
- You turned on the hardened runtime and showed `lldb` is refused with
  `Not allowed to attach to process`, and you can name one thing it costs a
  developer.

---

Back: [Chapter 32 - What Signing Protects](chapter-32-what-signing-protects.md)  
Next: [Chapter 34 - Writing a Better Check](chapter-34-writing-a-better-check.md)
