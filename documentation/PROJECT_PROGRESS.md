# PROJECT PROGRESS

## Current Position
- Stage: 4 (Ultrasonic Sensor Simulation)
- Step: 6 (firmware calibrating mftb tick rate against GPIO edge times) - PENDING

## Completed
- STAGES 1, 2, 3 COMPLETE (Stage 3 commit 6401e53).
- Stage 4, Step 1: syscon only has timebase control bits.
- Stage 4, Steps 2-3: tb_test: mftb advances (11031 ticks per 1000-iteration loop). Tick rate unverified.
- Stage 4, Steps 4-5: robot_tb has gpio_report process; GPIO_OUT changes logged with simulated time (verified).

## Key findings
- GPIO_BASE 0xc0007000: DATA_OUT 0x00, DATA_IN 0x04, DIR 0x08, DATA_SET 0x10, DATA_CLR 0x14. 32-bit readl/writel work.
- Clock 100 MHz. No PWM/timer hardware. Console = stderr, trace = stdout.
- End of run: main returns -> attn -> "end of test" assertion -> exit 1 (= success). Exit 0 from --stop-time = not finished.
- Build robot_tb: ghdl command from Stage 3 Step 8 without --workdir; mv robot_tb to simulation/. Run from microwatt/ (main_ram.bin symlink).
- robot_tb output: grep -a "GPIO_OUT" on stdout for pin-change log.

## Proposed decisions (not final)
- Pins: bit0 TRIG(out), bit1 ECHO(in), bits2-3 left dir, bits4-5 right dir, bit6/7 enables.
- PWM: software via GPIO.

## Open items
- mftb tick rate vs real time.
- core_debug.vhdl:375 and dcache.vhdl:976 assertions: causes NOT verified.
- Console logs core_100us / robot_20us not inspected.

## Exact Next Action
Write firmware/tb_cal (mftb before/after GPIO writes) (Stage 4 Step 6).
