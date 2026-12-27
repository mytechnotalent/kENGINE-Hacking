# Chapter 35 - The Threat Model

> **Before you start:** [Chapter 34 - Writing a Better Check](chapter-34-writing-a-better-check.md)
>
> **Goal:** Decide which of these defenses matter for a single-player game, and which are theater.
>
> **Files:** `docs/FACTS.txt`

You have met five defenses: a checksum, the sanity rules, code signing, the
hardened runtime, and the save loader's own gates. Some of them do real work. Some
of them are for show. This chapter sorts them, calmly and honestly, for one kind of
program: a game that one person plays alone.

## What each defense is for

- **The checksum (Chapter 23)** catches a file that was damaged — cut short, a
  flipped bit, a bad copy. It is error-detection, not security. Anyone who edits a
  save can compute the new checksum and write it in.
- **The sanity rules (Chapters 26 and 34)** refuse a save whose numbers could not
  come from playing. This is the defense that does the most work: it keeps the game
  from loading a state that would break it, and it is where you, the defender, say
  what "a real save" even means.
- **Code signing (Chapter 32)** seals the program's bytes. It proves the file was
  not changed since it was sealed, and lets macOS refuse a program that was
  tampered with.
- **The hardened runtime (Chapter 33)** tells the system to refuse debuggers and
  code injection into the running program.

## Who is the attacker?

For a single-player game, the "attacker" is usually the person playing it, on their
own computer. That one fact changes everything. They own the machine, the file, and
the program. They can edit a save and fix the checksum. They can re-sign the program
ad-hoc. They can run an un-hardened build. **No defense that runs on a computer can
stop the owner of that computer from changing a program on it.** And for a
single-player game, a player who edits their own save changes only their own
experience — no one else is harmed.

## Matter, or theater?

- **Sanity rules: matter.** Not as anti-cheat, but as **robustness**. They stop a
  malformed or impossible save from crashing or confusing the game. Every program
  that reads a file should check that the file makes sense.
- **Checksum: matters**, as what it is — a cheap catch for accidents and bad
  transfers. Do not mistake it for a lock.
- **Signing: matters for distribution, not against the owner.** It protects the
  person *downloading* the game from a copy changed in transit or by malware. It was
  never meant to lock the game against the hands that already hold it.
- **Hardened runtime: matters against third parties**, theater against the owner.
  It stops other software from injecting into your process. Turning it into an
  anti-cheat wall for a single-player game is wasted effort, and it costs you real
  debuggability.
- **Obfuscation and anti-debugger tricks sold as "stops cheating": theater.** They
  raise the cost a little and lose to anyone patient, while making the game harder
  to support and slower to run.

## The honest conclusion

Build the defenses that match a real threat. Error-detection for files. Sanity
rules so bad input cannot break you. Signing so the people who receive your program
can trust the copy they got. Spend nothing trying to stop the owner of a computer
from changing a single-player game they already control — that fight cannot be won,
and winning it would protect no one. Save the hard anti-tamper work for the places
where it defends someone other than the person at the keyboard.

## Checkpoint

- You can say who the realistic attacker of a single-player save is, and what that
  means for the defense.
- You can name the two defenses that do real work for a single-player game and say
  what each one protects.
- You can explain in one sentence why fighting the owner's debugger is theater for
  this kind of program.

---

Back: [Chapter 34 - Writing a Better Check](chapter-34-writing-a-better-check.md)  
Next: [Chapter 36 - The Final Challenge](chapter-36-the-crackme.md)
