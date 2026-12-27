# The Final Challenge

`kengine-crackme` is the kENGINE game with **three changes planted in it**, and
then **stripped** of its names. Your job is to find all three, using only the tools
from this book.

The three changes are:

1. a **data** change — one number in a table,
2. another **data** change — one number in a table,
3. a **code** change — one instruction turned into a no-op, which the running
   game barely shows.

## How to start

Build your own clean copy from `target` first. It is your answer key: the crackme
is the same program with three edits, so anything that differs is a lead.

```sh
cd ../target && make && cd ../crackme
shasum -a 256 -c kengine-crackme.sha256   # confirm you have the intended binary
```

The crackme needs the game's assets to run its self-check. Run it from your build:

```sh
cp ../crackme/kengine-crackme ../target/
cd ../target
codesign -f -s - kengine-crackme          # ad-hoc sign it so it will launch
HOME=/tmp/kh ./kengine-crackme --check     # compare its numbers with ./kengine --check
```

## What to hand in

For each of the three changes:

- the **address** (in the crackme) where it is,
- the **before and after** bytes or instruction,
- the **line of your own source** it changed,
- one sentence on **what it does** to the game.

Two of the changes move the numbers that `--check` prints. One does not — you will
have to find it by reading, not by running. The answer is in
[ANSWER.md](ANSWER.md); open it only after you have tried.
