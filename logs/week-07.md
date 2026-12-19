# Week 07 — Drill pack 1A–1D: bit manipulation and register operations

**Environment:** Ubuntu 26.04 (WSL), VS Code, gcc 15.2.0
**Build line:** `gcc -std=c17 -Wall -Wextra -pedantic -o bin/NAME NAME.c && ./bin/NAME`
**Logged:** 20 Dec 2026 (drills done during the W07 repair week; scores tracked with an AI tool at the time)

## Scores

| Drill | Topic | Score |
|---|---|---|
| 1A | Bit manipulation on paper | 19/20 (#18 wrong first time, corrected) |
| 1B | Single-bit operations in C | 12/12 outputs matched paper; 3 code defects found |
| 1C | Clearing one bit of a 32-bit register | 3/3 (Q1, Q2 below; Q3 not recorded — add when found) |
| 1D | Multi-bit field operations | 4/5 assessment questions (Q4 mask needed correction) |

---

## Drill 1A — paper, 19/20

**reg = 1011 0010 (0xB2)**

| # | Operation | Answer |
|---|---|---|
| 1 | set bit 0 | 10110011 |
| 2 | set bit 2 | 10110110 |
| 3 | set bit 7 | 10110010 (already 1, unchanged) |
| 4 | clear bit 1 | 10110000 |
| 5 | clear bit 4 | 10100010 |
| 6 | clear bit 3 | 10110010 (already 0, unchanged) |
| 7 | toggle bit 0 | 10110011 |
| 8 | toggle bit 5 | 10010010 |
| 9 | toggle bit 7 | 00110010 |
| 10 | read bit 1 | 1 |
| 11 | read bit 2 | 0 |
| 12 | read bit 6 | 0 |

**reg = 0100 1101 (0x4D)**

| # | Operation | Answer |
|---|---|---|
| 13 | set bit 1 | 01001111 |
| 14 | clear bit 0 | 01001100 |
| 15 | clear bit 6 | 00001101 |
| 16 | toggle bit 3 | 01000101 |
| 17 | read bit 7 | 0 |
| 18 | set bit 5, then clear bit 2 | **wrote 01001001 — wrong.** Correct: 01101001 |
| 19 | toggle bit 0 twice | 01001101 (unchanged) |
| 20 | clear bit 4, then read bit 4 | register 01001101, bit 0 |

**#18 error:** the second step was right but the first step's result was lost —
the set of bit 5 never made it into the final answer. This is my
stop-tracing-early pattern on a two-step operation: **write the state after
every step, including the last.**

---

## Drill 1B — in C, 12/12 matched paper

| Operation | Expression |
|---|---|
| set bit n | `reg \|= (1u << n);` |
| clear bit n | `reg &= ~(1u << n);` |
| toggle bit n | `reg ^= (1u << n);` |
| read bit n | `(reg >> n) & 1u` |

All twelve outputs from `reg = 0xB2` matched my paper answers. Also verified
that toggling the same bit twice restores the original value.

### Three defects in my own code

1. **Unreachable branches.** The menu `switch` was wrapped in
   `if (choice < 5 && choice > 0)`, so `case 5` and `default` could never run.
   `-Wall -Wextra -pedantic` stayed silent because each branch is valid C on its
   own. **Lesson: one owner of validation.**
2. **A read that destroyed the register.** `case 4` did
   `reg = reg >> 1; reg = reg & 1u;`. It only worked because `reg` was reset
   before each read. **Lesson: reading a register must never change it.**
3. **Two `main` functions in one block.** **Rule: one file per program;
   versions are commits, not filenames.**

---

## Drill 1C — 32-bit clear

- Q1: `reg = 0xFFFFFFFF; reg &= ~(1u << 7);` → `0xFFFFFF7F` ✔
- Q2: `reg = 0x00000000; reg &= ~(1u << 7);` → `0x00000000` ✔ (clear is idempotent)
- Q3: ← not recorded

---

## Drill 1D — fields, 4/5

**Paper, reg = 1101, field = bits 3–2, mask = 0x3u << 2:**

| Operation | Result |
|---|---|
| read | 11 |
| clear | 0001 |
| write 01 | 0101 |
| write 10 | 1001 |
| write 00 | 0001 |
| write 11 | 1101 |

**OR-only write of 01:** `1101 | 0100 = 1101`, unchanged. OR can't turn a 1
into a 0, so a field must be cleared before it's written.

**Assessment:**

| Q | Task | Answer |
|---|---|---|
| 1 | write 11 into bits 5–4 of 0x00000000 | 0x00000030 ✔ |
| 2 | write 01 into bits 7–6 of 0xFFFFFFFF | 0xFFFFFF7F ✔ |
| 3 | write 10 into bits 11–10 of 0xAAAAAAAA | 0xAAAAAAAA ✔ (field already held 10) |
| 4 | write 101 into bits 6–4 of 0x12345678 | 0x12345658 — **mask needed correction** to `0x7u << 4` |
| 5 | general write, mask 0x3, value 0x2, shift 12, reg 0xFFFFFFFF | 0xFFFFEFFF ✔ |

**Extra field exercises (all correct):**

| Operation | Register | Answer |
|---|---|---|
| read bits 11–10 | 0x00000B00 | 10 (2) |
| read bits 6–4 | 0x000000D0 | 101 (5) |
| clear bits 7–6 | 0x00000FFF | 0x00000F3F |
| clear bits 6–4 | 0x12345678 | 0x12345608 |
| clear bits 13–11 | 0xFFFFFFFF | 0xFFFFC7FF |

---

## Formula sheet

```c
reg |=  (1u << n);                                      // set bit
reg &= ~(1u << n);                                      // clear bit
reg ^=  (1u << n);                                      // toggle bit
bit  = (reg >> n) & 1u;                                 // read bit
value = (reg >> shift) & mask;                          // read field
reg &= ~(mask << shift);                                // clear field
reg  = (reg & ~(mask << shift)) | ((value & mask) << shift);  // write field
```

| Field width | Mask |
|---|---|
| 1 bit | 0x1 |
| 2 bits | 0x3 |
| 3 bits | 0x7 |
| 4 bits | 0xF |
| 8 bits | 0xFF |

## Concept sentences earned

- OR can only turn bits on, never off. Clear first, then OR.
- Set and clear are idempotent; toggle is not. A stray extra toggle is a bug; a
  stray extra set is not.
- A mask is as wide as its type, not as wide as I drew it. `~(1u << 4)` is
  `0xFFFFFFEF`, not `11101111`.
- Set and toggle agree only when the bit starts at 0, so toggle-based or OR-only
  init works on a fresh chip and fails the second time it runs.

## Open issue

"mask" means an **unshifted** width mask here (`0x3`, then `<< shift`), but a
**pre-shifted** mask in `w03/bits.c` `write_field`. Two meanings for one word
put a field in the wrong place with no compiler warning. **Pick one convention
before GPIO work in the winter block.**

## Still to improve

1. Accuracy when building masks (1D Q4; mask width missed again in the 19 Dec recall)
2. Writing the state after every step of a multi-step operation (1A #18)
3. Register access semantics, including write-1-to-clear registers (coming in RM0390)