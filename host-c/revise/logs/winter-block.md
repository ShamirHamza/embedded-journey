## WB0 day 2 — 20 Dec 2026 (session ran past midnight)

**Hours worked (excluding breaks):** 2 hours
**Energy at start:** 4/5

### Recall: 4.5/6 (day 1 was 1/4)
- ✔ OR, idempotence, set vs toggle on re-init
- ½ mask width: said 32 bits but didn't give the hex (`~(1u << 4)` = `0xFFFFFFEF`)
- ½ 2A #9: "array" now right, still missed "pointers **to functions**"
- ½ 2A #15: const right; wrongly said read-only means "un-accessible"

### Drill 2B: const table
- 3/4 rows first time (row 2 swapped; fixed by reading `const int *p` from the name)
- Position rule correct on the second attempt (first time measured from `p`, not from `*`)
- Compiler check (`consts.c`): **4/4 errors exactly where predicted**
  - `read-only location` = target locked (const before `*`)
  - `read-only variable` = pointer locked (const after `*`)

### Drill 2C: English → C, 6/7
- 1–6 correct. #7 first try `void *(q[16])(void)`, which reads as an array of
  functions (illegal). Caught by reading my own answer back.
  Correct: `void (*q[16])(void)`, an interrupt vector table.

### Part B redo (2 Nov practical): PASS
- Paper first: variable list, then a running-total table
- Calculator gave 2130; **paper table gave 2265**, the correct answer
- Left the extra row (i = 10) blank at first: the stop-tracing-early pattern, 5th time
- Program output `2265.000000` / `226.500000` matched the paper prediction exactly
- Review: `int i;` uninitialised at declaration (moved into the `for`); `main()` → `main(void)`

### Next
Day 3: W08 gate retest (Part A, 10 questions), 8/10 needed. Fresh, from memory.
"Explained" (the toolchain chain) moves to later this week.