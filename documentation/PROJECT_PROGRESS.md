# PROJECT PROGRESS

## Current Position
- Stage: 5 (Motor Driver and Motor Simulation)
- Step: 1 (design H-bridge + motor model and pin map) - NOT STARTED

## Completed
- STAGES 1-4 COMPLETE. Stage 4: hcsr04.vhdl verified (CPU at 10/30/100 cm; standalone at 10/30/300/450/0/-5).

## Key findings (verified)
- GPIO_BASE 0xc0007000: DATA_OUT 0x00, DATA_IN 0x04, DIR 0x08, DATA_SET 0x10, DATA_CLR 0x14. 32-bit readl/writel. DIR 1=output.
- HAS_GPIO=>true in testbench/robot_tb.vhdl; gpio_in 2-FF synchroniser. TRIG=gpio_out(0), ECHO->gpio_in(1).
- Clock 100 MHz; mftb tick = 10 ns; 5800 ticks per cm. No PWM/timer hardware (software PWM planned).
- Console = stderr, trace = stdout. Run robot_tb from microwatt/ (main_ram.bin symlink -> firmware .bin).
- End of run: main returns -> attn -> "end of test" -> exit 1; exit 0 from --stop-time = not finished. return 1 on timeout also exits 1.
- Run: robot_tb -gDISTANCE=N --stop-time=...
- Build robot_tb: core_tb ghdl command (no --workdir) with ../robot_peripherals/ultrasonic_sensor/hcsr04.vhdl before ../testbench/robot_tb.vhdl, mv robot_tb ../simulation/.
- Firmware: copy head.S/powerpc.lds/Makefile from firmware/gpio_test; include order stdint, stdbool, console.h, io.h, microwatt_soc.h; console_init(); no printf. Round distance to nearest cm.
- Paste one block at a time.

## Open items
- core_debug.vhdl:375 and dcache.vhdl:976 assertions: causes NOT verified.
- 300 cm CPU run >6 min, cause unknown. Firmware TIMEOUT path untested.
- GPIO write posting not investigated. HC-SR04 constants from memory.

## Exact Next Action
Stage 5 Step 1: decide motor pin map (bits 2-7) and write H-bridge/motor VHDL.
