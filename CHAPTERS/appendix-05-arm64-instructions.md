# Appendix A05 - The arm64 Instructions You Will See

> Part of [kENGINE Hacking](README.md). Reference — come back to it as you work.

You do not need to know every instruction to read a program. These are the ones the
book shows, and what each one does. "W" registers are 32 bits; "X" registers are 64;
"S" registers hold one float.

| Instruction | What it does |
| --- | --- |
| `stp Ra, Rb, [sp, #n]!` | Store pair: save two registers onto the stack (the prologue). |
| `ldp Ra, Rb, [sp], #n` | Load pair: restore two registers from the stack (the epilogue). |
| `add Rd, Rn, #n` | Add a number, or two registers, and keep the result in `Rd`. |
| `mov Rd, Rn` | Copy a value from one register to another. |
| `ldrsw Xd, [Xn, #off]` | Load a 32-bit value and sign-extend it to 64 bits (read an `int` field). |
| `adrp Xd, sym` | Form the page address of a symbol (the first half of "address of"). |
| `ldr Rt, [Xn, Xm, lsl #s]` | Load from memory; the `lsl` form is a table read, base plus scaled index. |
| `fmul Sd, Sn, Sm` | Multiply two floats. |
| `bl label` | Branch with link: call a function and remember where to return. |
| `orr Rd, Rn, #imm` | Bitwise OR: set bits. `s->events |= EV_HURT` becomes `orr w8, w8, #0x10`. |
| `ret` | Return to the caller, using the address saved in the prologue. |
| `nop` | Do nothing for one slot. The crackme replaces an `orr` with this (`0x1f2003d5`). |
| `cbz Rt, label` | Compare to zero and branch if the register is zero. |
| `b label` | Branch (jump) to a label, with no return. |

---

[Back to the index](README.md)
