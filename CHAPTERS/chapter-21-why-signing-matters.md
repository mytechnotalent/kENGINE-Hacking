# Chapter 21 - Why the Signature Matters

> **Before you start:** [Chapter 20 - From the Binary Back to the Source](chapter-20-binary-to-source.md)
>
> **Goal:** See that an edited, unsigned arm64 program will not run, and that re-signing is what lets a study copy start.
>
> **Files:** `target/kengine`

In every chapter so far you ran `codesign -f -s - study` after changing a copy, and
the book told you to trust it. This chapter shows what that command is for. You will
watch the operating system **refuse to run** an edited, unsigned copy of the program,
and then watch the same copy start the moment you re-sign it. This happens on your
own copies only; you never touch anyone else's software, and you delete the copies
when you finish.

## A plain copy still runs

Apple Silicon programs carry a code signature — a set of hashes of the program's own
pages. The real `kengine` is **ad-hoc signed** (sealed with no developer name). A
plain copy keeps that seal, so it runs:

```sh
cd target
cp kengine study-21
HOME=/tmp/kstudy ./study-21 --check | tail -2
```

```text
demo: The demo has ended
check: ok
```

So copying the file is fine. The seal is still valid because the bytes still match
the hashes inside it.

## Editing breaks the seal

Now change one value in the copy — the pistol damage from Chapter 18:

```sh
python3 -c "f=open('study-21','r+b'); f.seek(0x11c338); f.write(bytes([0x00,0x00,0xa0,0x41])); f.close()"
codesign -v study-21
```

```text
study-21: invalid signature (code or signature have been modified)
```

`codesign -v` ("verify") now says the signature no longer matches the bytes. Four
changed bytes were enough: the page's hash inside the seal no longer matches the
page on disk.

## The OS refuses to run it

Try to run the edited, unsigned copy:

```sh
HOME=/tmp/kstudy ./study-21 --check
echo "exit code: $?"
```

```text
exit code: 137
```

There is **no program output at all** — not one line. The kernel checked the
signature before the first instruction ran, found it broken, and killed the process.
The exit code `137` is `128 + 9`: the `+ 9` is signal 9, `SIGKILL`, the kill the
kernel delivers to a program whose code signature does not verify. Your terminal may
also print a `killed` notice. The game never got to say `kENGINE 1.2.0`.

## Re-signing lets the study copy run

Seal the copy again with an ad-hoc signature and run it once more:

```sh
codesign -f -s - study-21
HOME=/tmp/kstudy ./study-21 --check | tail -2
echo "exit code: $?"
```

```text
demo: The demo has ended
check: ok
exit code: 0
```

Now it runs and exits `0`. Re-signing rebuilt the hashes from the current bytes, so
the seal matches the edited program again.

## What ad-hoc signing is

`codesign -f -s - study-21` reads as: `-f` force (replace any existing signature),
`-s -` sign with the identity `-`, which means **ad-hoc** — a signature with no
developer certificate and no name attached. It simply hashes every page of the
program and stores those hashes inside the file, so the kernel can later check that
the bytes on disk still match. It proves nothing about **who** made the program and
gives it no special permissions; it only lets an `arm64` program run at all on this
machine. That is exactly what a study copy needs: not trust, just permission to
start so you can measure it.

## Put it back

```sh
rm study-21
```

Signing is also the thing a reverse engineer learns to respect from the other side.
It is why editing a shipped program is caught, and in Part 5 you will see what adding
*your own* checks on top of it can and cannot protect.

## Checkpoint

- You ran a plain copy (seal intact) and watched an edited copy get killed by the OS
  with exit code `137` and no output.
- You re-signed the edited copy with `codesign -f -s -` and it ran and exited `0`.
- You can explain in one sentence what ad-hoc signing does: it hashes the program's
  pages so the kernel will let it start, without vouching for who made it.

---

Back: [Chapter 20 - From the Binary Back to the Source](chapter-20-binary-to-source.md)  
Next: [Chapter 22 - The Save File by Hand](chapter-22-the-save-by-hand.md)
