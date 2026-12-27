# Chapter 32 - What Signing Protects

> **Before you start:** [Chapter 31 - Map Packs and Paths](chapter-31-map-packs-and-paths.md)
>
> **Goal:** Tamper with a signed copy and watch codesign catch it.
>
> **Files:** `target/kengine`

A signature is a seal over a program's bytes. If anyone changes the program
after it is sealed, the seal no longer fits, and macOS can tell. This chapter
seals a throwaway copy, changes one byte, and watches `codesign` catch it — then
re-seals it and watches it pass again.

## Sign a copy, never the real one

Work on a copy so your clean `kengine` is always there. An **ad-hoc** signature is
a seal with no name attached, and it costs nothing:

```sh
cd target
cp kengine study
codesign -f -s - study
```

```text
study: replacing existing signature
```

Now ask `codesign` to check the seal. `--verify` reads the program and compares it
with what the seal says it should be:

```sh
codesign --verify --verbose=2 study
```

```text
study: valid on disk
study: satisfies its Designated Requirement
```

"valid on disk" means every byte the seal covers is still the way it was when you
signed. The command also exits 0.

## Change one byte

The seal covers the program's **code** — the machine instructions. Flip a single
byte somewhere inside that code. One byte, out of a million and a half:

```sh
python3 - <<'EOF'
d = bytearray(open("study", "rb").read())
d[0x10000] ^= 0xFF          # flip one byte of the code
open("study", "wb").write(d)
EOF
```

Check the seal again:

```sh
codesign --verify --verbose=2 study
```

```text
study: invalid signature (code or signature have been modified)
In architecture: arm64
```

This time the command exits 1 — a failure. The seal stores a hash (a short
fingerprint) of every page of code. Change one byte and that page's fingerprint no
longer matches the one in the seal, so `codesign` reports the program was modified.

## Re-sign and it passes

Seal it again. Re-signing recomputes the fingerprints over the bytes that are there
now, so the new seal fits the changed program:

```sh
codesign -f -s - study
codesign --verify --verbose=2 study
```

```text
study: valid on disk
study: satisfies its Designated Requirement
```

The byte you flipped is still flipped. The seal passes because you sealed the
program as it is now.

## What the seal covers, and what it does not

- **It covers the whole Mach-O** — the code and the read-only data — plus the
  signing information itself. Any change after signing, by accident or on purpose,
  breaks it. That is strictly stronger than the checksum in Chapter 23, which
  guarded one file; this guards the program.
- **It does not prove who made it.** An ad-hoc seal has no name, and you just
  re-signed a program you edited. Anyone who can write the file can re-seal it. So
  the signature proves *"not changed since it was sealed"*, not *"came from a
  trusted author."*

That gap matters. Signing stops a program from being changed **under a seal macOS
is enforcing** — the subject of Chapter 33 — but it never stops the owner of the
computer from making their own copy and sealing that.

## Checkpoint

- You signed a copy and read `valid on disk` from `codesign --verify`.
- You flipped one byte and showed `codesign` reports
  `invalid signature (code or signature have been modified)`.
- You can say why re-signing makes the check pass again, and why that means a
  signature proves integrity, not origin.

---

Back: [Chapter 31 - Map Packs and Paths](chapter-31-map-packs-and-paths.md)  
Next: [Chapter 33 - Hardened Runtime](chapter-33-hardened-runtime.md)
