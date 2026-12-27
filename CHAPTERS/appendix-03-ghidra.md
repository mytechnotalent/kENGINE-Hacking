# Appendix A03 - Ghidra for This Course

> Part of [kENGINE Hacking](README.md). Reference — come back to it as you work.

Ghidra reads the program without running it and turns its instructions back into
something close to C. It takes a few chapters' worth of the book. These are the steps
to load the kENGINE build and move around it.

## Load the program

1. Start Ghidra. Choose **File > New Project**, pick **Non-Shared Project**, name it,
   and finish.
2. Choose **File > Import File** and pick `target/kengine`. Ghidra reads it as a
   **Mach-O** file for the **AARCH64** (arm64) processor. Accept the defaults and
   click **OK**.
3. Double-click `kengine` in the project tree. This opens the **CodeBrowser**.

## Run auto-analysis

4. The CodeBrowser asks *"analyze now?"* Click **Yes**.
5. Leave the default analyzers checked and click **Analyze**. A bar at the
   bottom-right shows the progress. Wait for it to finish before you read anything.

## Move around

6. **Symbol Tree** (left): open **Functions** to see every named function. The filter
   box at the bottom narrows the list as you type.
7. **Listing** (center): the instructions, address by address. Click an address to go
   to it; double-click a call to follow it.
8. **Decompiler** (right): the same function written as C-like code. It updates to
   match whatever you select in the Listing.

## Find a function by name

9. Press **G** (or **Navigation > Go To**), type a name such as `player_hurt`, and
   press **Enter**. The Listing and Decompiler jump to it. You can also type the name
   into the Symbol Tree filter and double-click the result.

---

[Back to the index](README.md)
