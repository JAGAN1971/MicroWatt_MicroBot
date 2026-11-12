# PROJECT PROGRESS

## Current Position
- Stage 5 (Motor Driver and Motor Simulation), Step 1: NOT STARTED.

## Completed (verified)
- Stage 1: environment, folders, docs, Git (commit 68ae59d).
- Stage 2: MicroWatt cloned (f341bed), built with make (exit 0), hello_world ran, console text seen, VCD viewed in GTKWave.
- Stage 3: robot_tb with HAS_GPIO builds; gpio_test firmware ran on the CPU; GPIO read/write verified with readl/writel (commit 6401e53).
- Stage 4: mftb works, 1 tick = 10 ns, 5800 ticks per cm; hcsr04.vhdl written; sensor wired into robot_tb; CPU measured 10, 30, 100 cm correctly; standalone hcsr04_tb verified 10/30/300/450 cm and silent for 0 and -5 (commit b68615a).

## Open items (NOT verified)
- core_debug.vhdl:375 assertions (5 and 15 ns) and dcache.vhdl:976 assertion (575 ns): causes unknown; runs still complete.
- 300 cm run on the full CPU took over 6 minutes, cause unknown. Firmware TIMEOUT path untested on the CPU.
- GPIO writes appear posted (pin changes slightly after the next mftb); not investigated.
- HC-SR04 constants (10 us trigger, 200 us delay, 400 cm range, 38 ms) are from memory.
- Pygame window under WSLg not tested (GTKWave works).
- Console logs core_100us and robot_20us were never read.

## Exact Next Action
Stage 5 Step 1: choose motor pin map and write the H-bridge and motor VHDL models (standalone first, as hcsr04 was).
