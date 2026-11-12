# PROJECT MASTER

## Objective
Fully simulated (no physical hardware) autonomous obstacle-avoiding MicroBot controlled by the original 64-bit OpenPOWER MicroWatt processor. No FPGA boards, real motors/sensors, or external boards.

## Architecture
Embedded C firmware (runs ON MicroWatt) -> MicroWatt core (VHDL) -> existing SoC + Wishbone -> GPIO (existing, enabled via HAS_GPIO) -> behavioural models (HC-SR04, dual H-bridge, left/right DC motor) -> virtual robot model -> log files -> Python 2D visualisation (display only, no control decisions).

## Rules
- MicroWatt makes ALL control decisions; Python only visualises.
- Original microwatt/ source is never modified. Custom code lives in testbench/, robot_peripherals/, firmware/, simulation/, visualization/.
- Never invent file names, addresses or outputs; verify from the repo.
- GHDL simulation is not FPGA synthesis.
- One small step at a time; never mark unverified work complete.

## Firmware policy (adjustable)
Greater than 30 cm: forward. 15-30 cm: slow. 15 cm or less: stop and turn. Invalid/timeout: stop safely. distance_cm = echo_us / 58.

## Roadmap
1 Environment, 2 MicroWatt sim, 3 SoC/peripherals, 4 Ultrasonic sensor, 5 Motor driver and motors, 6 Robot firmware, 7 Full hardware sim, 8 Python visualisation, 9 Verification, 10 Demo and docs.

## Technical decisions
- Root: ~/MicroWatt_MicroBot (Linux filesystem in WSL2).
- Reuse existing GPIO (gpio.vhdl, 32 bits) instead of writing new peripherals. No PWM/timer exists in the SoC; use software PWM via GPIO.
- Own top-level testbench testbench/robot_tb.vhdl (copy of core_tb pattern with HAS_GPIO=>true).
- Tentative pin map: bit0 TRIG (out), bit1 ECHO (in), bits2-3 left motor dir, bits4-5 right motor dir, bits6-7 enables. Motor pins NOT yet implemented.
- Git ignores build products (*.o, *.elf, *.bin, *.hex) and simulation/.
