# Winter block log

## WB0 day 1 — 19 Dec 2026 (session ran past midnight)

**Hours worked (excluding breaks):** ← 2:45 hrs
**Energy at start:** 3/5

### Session question
"I'm back after a long gap. How should I resume?"
**Answer:** Measure what's left with closed-book recall before rereading
anything, re-cover the gaps on paper, then continue with the next item.

### Recall: 1/4
| Sentence | Mark | Error |
|---|---|---|
| OR can only turn bits on, never off | 0 | wrote that OR can reset a bit: the opposite |
| Set/clear idempotent, toggle not | ½ | missed that set and clear are safe to repeat |
| Mask is as wide as its type | 0 | wrote "8 bits" |
| Set and toggle agree only from 0 | ½ | condition right, reason missing |

### Re-cover on paper
- Table A (OR can't clear): correct
- Table B (mask width): 2/3. Wrong: thought a hand-typed `0xEF` leaves bits
  8–31 alone. It is really `0x000000EF`, so AND **clears** bits 8–31.
  **Mask width is still not solid. Recall it again next session.**
- Table C (set vs toggle on re-init): correct
  - Toggle's result depends on the previous value; set's doesn't. After reset the
    bit is 0, so toggle happens to match set. The second init run flips it back off.

### Drill 2A: 11.5/15 (first attempt)
- 1–6, 8, 10–13 correct
- #7 ½: a function *returns a pointer*, it doesn't "point to"
- #9 0: f is an **array** of 4 pointers to functions, not a function
- #14, #15 0: blank, forgot volatile
- Retries: #9 ½ (missed "to functions": a pointer can't take input),
  #14 1, #15 ½ (said "constant but changeable")
- **Said them out loud:** ← yes / no

**Lesson from #15:** `const` doesn't mean the value never changes. It means I
can't write to it through this name. `volatile const` = hardware changes it,
I only read it: a status register.

**Error pattern seen again:** saying a pointer "takes input". Only functions
take input. This is the comparing-different-kinds-of-thing mistake.

### Toolchain session: DONE (outstanding since October)
| Tool | Version | Job |
|---|---|---|
| arm-none-eabi-gcc (+ binutils) | 14.2.1 | compile and link C for the ARM chip |
| OpenOCD | 0.12.0 | talks to the ST-LINK, loads programs, controls the CPU |
| gdb-multiarch | 17.1 | debugger, connects to OpenOCD on port 3333 |
| usbipd-win | 5.3.0 | passes the ST-LINK's USB from Windows into WSL |

**Success checks:**
- `lsusb`: `0483:374b STMicroelectronics ST-LINK/V2.1`
- OpenOCD: `Target voltage: 3.247989`, `Cortex-M4 r0p1 processor detected`,
  `6 breakpoints, 4 watchpoints`, listening on port 3333. Works without sudo.

**Blockers fixed on the way (not toolchain):**
- Forgot the WSL password: reset via `wsl -d Ubuntu-26.04 -u root` → `passwd hpsh`
- Broken apt (interrupted `libheif` upgrade): fixed with `sudo apt --fix-broken install`

**Commands to remember:**
- After every replug or restart (PowerShell): `usbipd attach --wsl --busid 2-4`
- Check the chip: `openocd -f interface/stlink.cfg -f target/stm32f4x.cfg` (Ctrl+C to stop)

### Also done
- `logs/week-07.md` written and committed: Drills 1A–1D (19/20, 12/12, 3/3, 4/5)

### Next
WB0 day 2: recall → Drill 2B → Drill 2C → Part B redo → "Explained": the toolchain chain.
Day 3: W08 gate retest, 8/10.
Open: pick one meaning of "mask" (shifted or unshifted) before GPIO work.

25-28 Dec, WB0 day 3
Gate retest: 5/10, not passed (2 Nov: 3.5/10)
Repaired: Q2, Q3, Q4, Q6, Q8, Q10
Weakest: Q8 volatile, Q10 array length
Hours: 2 hours
Next: fresh retest, 10 new questions, 8 to pass

28 Dec, WB0 closed, WB1 started
Fresh gate retest: 8.4/10, PASSED (2 Nov 3.5, 25 Dec 5)
RM0390 drill, RCC_AHB1ENR: 3/3 in 8 min
LD2 lit from registers using GDB + OpenOCD
RCC_AHB1ENR = 0x00000001, GPIOA_MODER = 0xA8000400, GPIOA_ODR = 0x00000020
Lesson: = overwrites all 32 bits, and would have cut off the debug pins
Hours: 4 hrs
PB6 paper drill: registers 2/3, addresses 2/2, values 2/3
Next: boot process, startup.c and linker.ld

31 Dec, WB1: how the chip starts
PC8 paper drill, with steps: registers 2/3, addresses 2/3, values 2/3
Read flash: 0x08000000 = 200004b8, 0x08000004 = 080025a5
First word -> msp (RAM, stack). Second word -> pc (flash, code)
Mistake: swapped msp and pc by following the screen order
Hours: 1 Hr
Next: vector table, linker.ld, startup.c

1 Jan, WB1: first own program on the chip
PB10 paper drill, without steps: 9/9
Start-up recall: 1/2 (pc: added the 1 instead of removing it)
Wrote startup.c and linker.ld, flashed with OpenOCD, Verified OK
LD2 comes on after power-off, no debugger
Hours: 3 hrs
Next: .data and .bss
What must my program put at the start of flash? - My program must put the vector table at the start of flash: first the starting stack address, then the address of Reset_Handler.