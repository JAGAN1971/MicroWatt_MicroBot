# PROJECT MASTER

## Objective
Build a fully simulated (no physical hardware) autonomous obstacle-avoiding MicroBot
controlled by the original 64-bit OpenPOWER MicroWatt processor.

## Non-goals
No FPGA boards (e.g. Arty A7), real motors/sensors/batteries/chassis, or Jetson/external boards.

## Architecture
Embedded C firmware (runs ON MicroWatt)
 -> Original MicroWatt core (VHDL)
 -> Existing MicroWatt SoC + Wishbone interconnect
 -> Memory-mapped peripherals (only those found MISSING after repo inspection):
    GPIO, PWM/motor control, Timer, UART
 -> Behavioural models: HC-SR04 sensor, dual H-bridge, left motor, right motor
 -> Virtual robot movement model
 -> Simulation output / logs (file-based trace first)
 -> Python 2D visualization (DISPLAY ONLY, no control decisions)

## Architecture Rules
- MicroWatt executes the C firmware and makes ALL control decisions.
- Python only visualizes simulation output.
- Reuse original MicroWatt + Wishbone wherever possible.
- Inspect the real repo before deciding which peripherals to create.
- Do not assume GPIO/PWM/timer/UART exist. Implement only what is missing.
- Keep custom modules separate from original MicroWatt sources.
- Never invent file names, module names, register addresses, compiler options or outputs.
- GHDL simulation is NOT FPGA synthesis or physical hardware.

## Tools
| Purpose | Tool |
|---|---|
| Processor | Original OpenPOWER MicroWatt |
| HDL | VHDL |
| Simulation | GHDL |
| Waveforms | GTKWave |
| Firmware | C + POWER cross-compiler |
| Visualization | Python + Pygame (or similar) |
| Bus | Wishbone |
| Verification | VHDL testbenches; Cocotb only if useful/compatible |

## Initial Firmware Policy (adjustable)
| Distance | Action |
|---|---|
| > 30 cm | Forward |
| 15-30 cm | Reduce speed |
| <= 15 cm | Stop and turn |
| Invalid / timeout | Stop safely |
Sensor relation: distance_cm = echo_pulse_width_us / 58

## Roadmap
1. Environment setup
2. MicroWatt processor simulation
3. SoC and peripheral integration
4. Ultrasonic sensor simulation
5. Motor driver and motor simulation
6. Embedded C firmware
7. Complete hardware simulation
8. Python 2D visualization
9. Verification and testing
10. Final demonstration and documentation

## Working Rules
- One small step at a time; wait for user's real output before proceeding.
- Never mark an unverified task as completed.
- Update these docs after each completed step.
- Warn the user before the chat gets too long so they can run "Prepare Project Handover".

## Important Technical Decisions
- Project root: ~/MicroWatt_MicroBot (Linux filesystem inside WSL2, not /mnt/c).
- Original MicroWatt source is cloned into microwatt/ and left unmodified.
