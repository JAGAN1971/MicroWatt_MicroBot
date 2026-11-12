# PROJECT PROGRESS

## Current Position
- Stage: 4 (Ultrasonic Sensor Simulation)
- Step: 11 (make distance_cm changeable; test several distances, >400 and <=0) - NOT STARTED

## Completed
- STAGES 1, 2, 3 COMPLETE (commit 6401e53).
- Stage 4, Steps 1-7: mftb works; 1 tick = 10 ns VERIFIED (5800 ticks/cm).
- Stage 4, Step 8: hcsr04.vhdl written (robot_peripherals/ultrasonic_sensor).
- Stage 4, Steps 9-10: sensor wired into robot_tb (TRIG=gpio_out(0), ECHO->gpio_in(1)); sensor_test firmware measured 579998 ticks = 99 cm for a 100 cm obstacle (rounding needed). VERIFIED.
- Git: last commit bb0d46a; later docs/firmware/testbench/hcsr04 changes UNCOMMITTED.

## Key findings (verified)
- GPIO_BASE 0xc0007000: DATA_OUT 0x00, DATA_IN 0x04, DIR 0x08, DATA_SET 0x10, DATA_CLR 0x14. 32-bit readl/writel. DIR 1=output.
- HAS_GPIO=>true in testbench/robot_tb.vhdl. gpio_in has 2-FF synchroniser.
- Clock 100 MHz. No PWM/timer hardware (software PWM planned).
- Console = stderr, trace = stdout. Run robot_tb from microwatt/ (main_ram.bin symlink -> firmware .bin).
- End of run: main returns -> attn -> "end of test" -> exit 1; exit 0 from --stop-time = not finished. return 1 on timeout also gives exit 1: read console text.
- Build robot_tb: core_tb ghdl command (no --workdir) with ../robot_peripherals/ultrasonic_sensor/hcsr04.vhdl before ../testbench/robot_tb.vhdl, then mv robot_tb ../simulation/.
- Firmware: copy head.S/powerpc.lds/Makefile from firmware/gpio_test; sed name; include order stdint, stdbool, console.h, io.h, microwatt_soc.h; console_init(); no printf.
- Paste one block at a time (long heredocs got corrupted).

## Proposed decisions (not final)
- Pins: bit0 TRIG(out), bit1 ECHO(in), bits2-3 left motor dir, bits4-5 right motor dir, bit6/7 enables.

## Open items
- core_debug.vhdl:375 and dcache.vhdl:976 assertions: causes NOT verified.
- Console logs core_100us / robot_20us not inspected.
- GPIO write posting not investigated.
- HC-SR04 constants (10 us, 200 us, 400 cm, 38 ms) from memory, unverified.

## Exact Next Action
Make distance_cm changeable per run (generic or scripted process) and test 10, 30, 450 and 0 cm.
