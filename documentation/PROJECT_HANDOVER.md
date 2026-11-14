# PROJECT HANDOVER (Stage 6, Step 5 in progress)

## How to continue
Read PROJECT_MASTER.md, PROJECT_PROGRESS.md and the CONSOLIDATED REFERENCE at the end of COMMANDS_AND_RESULTS.md. Check the real state with ls, git log and git status. Do not repeat completed work. One small step at a time, wait for real output, never mark unverified work complete.

## Status
Stages 1-5 complete. Stage 6 Steps 1-4 complete. Step 5 (wall and closed loop) started, unverified.

## Step 5 design (issued, not confirmed applied)
- robot_tb.vhdl: generic WALL_MM : integer := 0 (0 = no wall); add "use ieee.math_real.all;"; process wall_proc waits 100 us/SCALE then, if WALL_MM > 0, sets distance_cm <= (WALL_MM - x_mm)/10/cos(theta) clamped 1..400 (400 if cos < 0.05).
- Caution: distance_cm is a signal initialised from DISTANCE and driven by wall_proc, so check for multiple-driver issues when compiling.
- robot.c: loop 400 passes, print only when action changes. Then run with -gSCALE=100 -gWALL_MM=600 and read POSE lines: the robot should drive forward, slow, then turn near the wall.
- Known unit trap: POSE x/y are tenths of mm, th is milli-rad.

## Key verified facts
- GPIO 32-bit readl/writel work; DIR 1=output; 2-flop input synchroniser.
- Distance measured at SCALE 100 within a few ticks (rounded with +29).
- Echo of 0 distance gives no echo, so the firmware prints d=-1 STOP (invalid) (timeout path now verified).

## Unresolved
See open items in PROJECT_PROGRESS.md.

## Exact next action
Run the checks listed under "Exact Next Action" in PROJECT_PROGRESS.md, then finish Step 5.
Later: Stage 7 full simulation run and log, Stage 8 Python/Pygame viewer reading POSE lines, Stage 9 verification, Stage 10 documentation (state that time is scaled).
