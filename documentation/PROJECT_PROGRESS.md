# PROJECT PROGRESS

## Current Position
Stage 6 (Robot firmware), Step 5: closed loop with a wall. IN PROGRESS, NOT VERIFIED.
The last two edits (firmware check, testbench edit adding WALL_MM and wall_proc) were issued but the user had not pasted their output. Check the real state of testbench/robot_tb.vhdl first.

## Completed (verified)
- Stage 1: environment, folders, docs, Git.
- Stage 2: MicroWatt cloned (f341bed), built, hello_world ran, VCD viewed in GTKWave.
- Stage 3: robot_tb with HAS_GPIO builds; gpio_test firmware verified GPIO read/write with readl/writel.
- Stage 4: mftb = 1 tick per 10 ns (5800 ticks/cm at SCALE 1); hcsr04.vhdl verified on CPU (10/30/100 cm) and standalone (10/30/300/450 cm, silent for 0 and -5).
- Stage 5: hbridge.vhdl and dc_motor.vhdl verified standalone; motor_test and motor_s100 verified on CPU through GPIO bits 2-7 (forward, reverse through zero, stop). SCALE generic verified on hcsr04 (1 and 100), dc_motor (1 only standalone; 100 via CPU run).
- Stage 6 Step 1: robot_model.vhdl verified standalone at SCALE 1 (forward 300 mm, 90 degree spin, then 300 mm sideways).
- Stage 6 Steps 2-3: robot_model wired into robot_tb; POSE log verified (203 lines in 3 ms at SCALE 100).
- Stage 6 Step 4: firmware/robot/robot.c on the CPU: 50 cm -> FORWARD, 20 cm -> SLOW alternating, 10 cm -> TURN, no echo -> d=-1 STOP (invalid).

## Git (partly unconfirmed)
Confirmed: c89813e "Stage 6: robot pose model and standalone test". Commits after it ("Stage 6: pose log in robot_tb", "Stage 6: robot obstacle-avoidance firmware verified") were issued but their output was not seen. Run git log --oneline | head -5 and git status --short.

## Open items (NOT verified)
- Step 5 edits: whether WALL_MM generic, math_real use clause and wall_proc landed in robot_tb.vhdl; not compiled.
- Firmware loop is only 6 passes; Step 5 needs ~400 passes and printing only on action change.
- Boundaries 15/16/30/31 cm untested. PWM averaging in dc_motor (samples drive once per update) untested.
- Assertions core_debug.vhdl:375 (5/15 ns) and dcache.vhdl:976 (575 ns): causes unknown; runs complete.
- GPIO writes appear posted; not investigated. HC-SR04 constants (10 us trigger, 200 us delay, 400 cm, 38 ms) are from memory.
- Pygame window under WSLg untested (GTKWave works).
- 300 cm run at SCALE 1 on the CPU took over 6 minutes; cause unknown.

## Exact Next Action
1. cd ~/MicroWatt_MicroBot; git log --oneline | head -5; git status --short; grep -n -E "WALL_MM|math_real|wall_proc" testbench/robot_tb.vhdl; tail -3 testbench/robot_tb.vhdl
2. If the wall edits are missing or half-applied, redo them (design in PROJECT_HANDOVER.md), then rebuild robot_tb and run.
3. Edit firmware/robot/robot.c: loop 400 passes, print only when action changes. Run with -gSCALE=100 -gWALL_MM=600 --stop-time about 20ms and read the POSE log.
