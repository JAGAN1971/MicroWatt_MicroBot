# PROJECT HANDOVER (state at commit b68615a)

## How to continue
Read PROJECT_MASTER.md, PROJECT_PROGRESS.md and COMMANDS_AND_RESULTS.md (consolidated reference at the end). Verify the environment with ls and git log. Do not repeat completed work. Give one small step at a time, explain it, wait for real output, never mark unverified work complete.

## Status
Stages 1-4 complete. Stage 5 (motor driver and motors) not started.

## Key verified facts
- MicroWatt (f341bed) simulates with GHDL; core_tb and our robot_tb both work.
- GPIO exists but is off by default (HAS_GPIO=false); enabled in testbench/robot_tb.vhdl. 32-bit readl/writel OK. 2-FF input synchroniser.
- Clock 100 MHz; mftb counts one tick per 10 ns.
- Sensor: TRIG=gpio_out(0), ECHO->gpio_in(1), model robot_peripherals/ultrasonic_sensor/hcsr04.vhdl (ports trig, echo, distance_cm integer). robot_tb has generic DISTANCE (default 100) set with -gDISTANCE=N.
- Firmware must call console_init(); no printf; include order stdint, stdbool, console.h, io.h, microwatt_soc.h. Round distance to nearest cm.

## Important files
testbench/robot_tb.vhdl, testbench/hcsr04_tb.vhdl, robot_peripherals/ultrasonic_sensor/hcsr04.vhdl, firmware/{gpio_test,tb_test,tb_cal,sensor_test}/, documentation/*.md.

## Unresolved
See open items in PROJECT_PROGRESS.md: assertion causes, slow 300 cm CPU run, untested TIMEOUT path, GPIO write posting, unverified HC-SR04 constants, Pygame under WSLg.

## Exact next action
Stage 5 Step 1: decide the motor pin map (bits 2-7) and write a standalone H-bridge/motor VHDL model with its own small testbench, like hcsr04.
Reminder: this chat was ended by length, so confirm that all four files saved before relying on them.
