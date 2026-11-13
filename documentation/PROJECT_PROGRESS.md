# PROJECT PROGRESS

## Current Position
- Stage 5, Step 7: find and reduce simulation trace cost (performance) - NOT STARTED

## Completed (verified)
- Stages 1-4 (see MASTER/HANDOVER).
- Stage 5: hbridge.vhdl, dc_motor.vhdl (standalone tests pass); both wired in robot_tb (pins L in1=2,in2=3,en=6; R in1=4,in2=5,en=7); motor_test firmware verified on CPU. Commits up to 8c061e2; motor wiring/firmware uncommitted.

## Open items
- Simulation speed ~37 s per simulated ms; cause suspected to be report-note trace.
- PWM aliasing in dc_motor (samples drive every 100 us) untested.
- Assertions core_debug.vhdl:375, dcache.vhdl:976 unexplained. Firmware TIMEOUT path untested.
- Pygame under WSLg untested. HC-SR04 constants from memory.

## Exact Next Action
Find where the "report note" trace originates (grep report in core files) and test GHDL options to suppress it without editing originals.
