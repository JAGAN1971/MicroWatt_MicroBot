# PROJECT PROGRESS

## Current Position
Stage 6 complete through Step 5h. Next: Step 6 (see the turn complete) then Stage 7.

## Completed (verified)
- Stage 1: environment, folders, docs, Git.
- Stage 2: MicroWatt cloned (f341bed), built, hello_world ran, VCD viewed in GTKWave.
- Stage 3: robot_tb with HAS_GPIO; gpio_test verified GPIO read/write (readl/writel).
- Stage 4: mftb 1 tick = 10 ns; hcsr04.vhdl verified on CPU (10/30/100 cm) and standalone (10/30/300/450 cm; silent for 0, -5); SCALE=1 and 100 verified.
- Stage 5: hbridge, dc_motor verified standalone and from CPU (forward, reverse through zero -1000, stop) at SCALE 100.
- Stage 6: robot_model verified standalone (300 mm, 90 deg spin, 300 mm). POSE log format verified. firmware/robot/robot.c verified on CPU: 50 cm FORWARD, 20 cm SLOW alternating, 10 cm TURN, no echo -> d=-1 STOP (invalid) (timeout path verified).
- Stage 6 wall loop (robot.c, 400 passes, prints on action change), run -gSCALE=100 -gGAIN=100 -gWALL_MM=600 --stop-time=2ms (real 2m04s): console d=60 FORWARD, d=27 SLOW on, d=12 TURN. POSE: x rises to 5473, then holds at 5500 (wall stop); d falls 23..6 then 5; left motor ramps 900 -> -1000, right 1000; th rises slowly (57 milli-rad at 39 us). Earlier version (GAIN also scaling turn, no wall stop) drove through the wall and flip-flopped d=400/1.

## Git (partly unconfirmed)
Confirmed: 553b391 "Stage 6: GAIN, wall_proc, robot firmware 400 passes". The commit "Stage 6: wall stop and forward-only gain, closed loop verified" and this handover commit were issued; check git log.

## Open items (NOT verified)
- Robot clearing the wall and resuming FORWARD not yet seen (turn too slow for 2 ms run).
- Boundaries 15/16/30/31 cm untested. Slow-mode averaging in dc_motor (samples drive once per update) untested.
- Assertions core_debug.vhdl:375 (5/15 ns) and dcache.vhdl:976 (575 ns) unexplained; runs complete.
- GPIO writes appear posted; not investigated. HC-SR04 constants (10 us, 200 us, 400 cm, 38 ms) from memory.
- Pygame window under WSLg untested (GTKWave works).
- The first 6-pass robot.c is only in Git history (commit 51208c5).

## Exact Next Action
1. cd ~/MicroWatt_MicroBot; git log --oneline | head -4; git status --short
2. Step 6: add a TURN_GAIN (faster-than-physical turn, not 100x) or run ~6 ms in the background, to see the robot turn away and resume FORWARD. Then Stage 7 (full run + log files), Stage 8 (Pygame viewer reading POSE lines).
