# PROJECT MASTER

## Objective
Fully simulated (no physical hardware) autonomous obstacle-avoiding MicroBot controlled by the original 64-bit OpenPOWER MicroWatt. No FPGA boards, real motors/sensors, or external boards.

## Architecture
C firmware (runs ON MicroWatt) -> MicroWatt core (VHDL, GHDL) -> SoC + Wishbone -> existing GPIO (HAS_GPIO=>true in our testbench) -> VHDL behavioural models (HC-SR04, 2 H-bridges, 2 DC motors, robot pose model with wall stop, wall/distance process) -> POSE log lines -> Python 2D viewer (display only).

## Rules
- MicroWatt makes ALL control decisions. Python only visualises the log.
- microwatt/ is a git submodule pinned to f341bed; never modified. Custom code lives in testbench/, robot_peripherals/, firmware/, simulation/, visualization/.
- Never invent file names, addresses or outputs. Verify every saved file/edit with grep/wc/tail (an edit silently failed to save once; guessed sed patterns missed several times).
- GHDL simulation is not FPGA synthesis.
- One small step at a time; never mark unverified work complete.

## Firmware policy
Greater than 30 cm: forward. 16-30 cm: slow (enable alternates each pass). 15 cm or less: stop and turn left. Invalid/timeout: stop.

## Roadmap
1 Environment, 2 MicroWatt sim, 3 SoC/peripherals, 4 Ultrasonic sensor, 5 Motors, 6 Robot firmware, 7 Full hardware sim, 8 Python visualisation, 9 Verification, 10 Demo and docs.

## Technical decisions
- Root: ~/MicroWatt_MicroBot (WSL2 Linux filesystem).
- Reuse existing 32-bit GPIO. No PWM/timer in SoC. Pin map: bit0 TRIG out, bit1 ECHO in, bit2 L in1, bit3 L in2, bit4 R in1, bit5 R in2, bit6 L en, bit7 R en. DIR value 0xFD.
- CPU simulation costs about 54 s real per simulated ms. Removing report lines did not help (tested in a scratch copy, deleted). So the world is accelerated:
  - SCALE (generic of hcsr04, dc_motor, robot_model, robot_tb): divides time constants. Use 100.
  - GAIN (robot_model, robot_tb): multiplies FORWARD speed only (turn rate stays physical). Use 100.
  - WALL_MM (robot_tb, robot_model): wall at x=WALL_MM; robot x clamped to WALL_MM-50; wall_proc computes sensor distance = (WALL_MM-x)/cos(theta).
  - All of this is NOT physical timing/speed; the final report must say so. CPU decisions are real.
- Git ignores build products (*.o, *.elf, *.bin, *.hex) and simulation/.
