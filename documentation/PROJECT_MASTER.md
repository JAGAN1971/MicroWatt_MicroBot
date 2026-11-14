# PROJECT MASTER

## Objective
Fully simulated (no physical hardware) autonomous obstacle-avoiding MicroBot controlled by the original 64-bit OpenPOWER MicroWatt. No FPGA boards, real motors/sensors, or external boards.

## Architecture
C firmware (runs ON MicroWatt) -> MicroWatt core (VHDL, GHDL) -> existing SoC + Wishbone -> existing GPIO (enabled with HAS_GPIO=>true) -> behavioural models in VHDL (HC-SR04, H-bridge x2, DC motor x2, robot pose model, wall/distance process) -> POSE log lines -> Python 2D visualiser (display only).

## Rules
- MicroWatt makes ALL control decisions. Python only visualises the log.
- microwatt/ (git submodule, pinned to f341bed) is never modified. Custom code lives in testbench/, robot_peripherals/, firmware/, simulation/, visualization/.
- Never invent file names, addresses or outputs; verify from the repo.
- GHDL simulation is not FPGA synthesis.
- One small step at a time; never mark unverified work complete.
- Verify every saved file (grep/wc/tail): one earlier file silently failed to save.

## Firmware policy (adjustable)
Greater than 30 cm: forward. 16-30 cm: slow. 15 cm or less: stop and turn. Invalid/timeout: stop safely.

## Roadmap
1 Environment, 2 MicroWatt sim, 3 SoC/peripherals, 4 Ultrasonic sensor, 5 Motor driver and motors, 6 Robot firmware, 7 Full hardware simulation, 8 Python visualisation, 9 Verification, 10 Demo and docs.

## Technical decisions
- Root: ~/MicroWatt_MicroBot (Linux filesystem in WSL2).
- Reuse existing GPIO (32 bits) instead of new bus peripherals. No PWM/timer exists in the SoC; speed reduction is done in software by alternating the enable pins.
- Own top-level testbench testbench/robot_tb.vhdl (core_tb pattern with HAS_GPIO=>true).
- Pin map: bit0 TRIG (out), bit1 ECHO (in), bit2 L in1, bit3 L in2, bit4 R in1, bit5 R in2, bit6 L enable, bit7 R enable. GPIO DIR value 0xFD.
- TIME SCALE: the CPU simulates at roughly 40-60 s real time per simulated ms, so the world runs faster than real time. A generic SCALE divides the sensor, motor and pose-model time constants. Use SCALE=100. CPU decisions are still made by the firmware. Timing is NOT physical; state this in the final report.
- Git ignores build products (*.o, *.elf, *.bin, *.hex) and simulation/.
