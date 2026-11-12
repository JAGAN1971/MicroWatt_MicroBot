# PROJECT PROGRESS

## Current Position
- Stage: 3 (SoC and Peripheral Integration)
- Step: 17 (investigate exit code 1; check gpio_test.vcd size) - PENDING

## Completed
- STAGE 1 COMPLETE (commit 68ae59d).
- STAGE 2 COMPLETE.
- Stage 3, Steps 1-15: SoC/GPIO analysis, robot_tb (HAS_GPIO) builds, firmware template, gpio_test.bin built.
- Stage 3, Step 16: gpio_test ran on simulated MicroWatt; all GPIO register reads/writes correct via readl/writel (verified). Bus communication to GPIO VERIFIED.

## Key findings
- GPIO_BASE 0xc0007000 regs: DATA_OUT 0x00, DATA_IN 0x04, DIR 0x08, DATA_SET 0x10, DATA_CLR 0x14. 32-bit readl/writel work.
- Clock 100 MHz. No PWM/timer in SoC. Console = stderr, trace = stdout.
- Run robot_tb from microwatt/ (main_ram.bin relative; currently -> gpio_test.bin).
- Firmware build: make in firmware/gpio_test (cross-compiler verified).

## Proposed decisions (not final)
- Pins: bit0 TRIG, bit1 ECHO, bits2-3 left dir, bits4-5 right dir, bit6/7 enables.
- PWM: software via GPIO. Echo timing: test mftb in Stage 4.

## Open items
- robot_tb exit code 1 after main returns: cause unverified.
- core_debug.vhdl:375 assertions at 5/15 ns: NOT verified.
- Console logs core_100us / robot_20us not inspected.
- gpio_test.vcd size unchecked.
- Stage 3 "PWM/timer" decision still to finalise.

## Exact Next Action
Check gpio_test.vcd size, delete if large, inspect end of stdout for stop reason (Stage 3 Step 17).
