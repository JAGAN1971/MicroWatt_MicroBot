# COMMANDS AND RESULTS

## Stage 1, Step 1: Environment check (host: hp@DESKTOP-NF720QB)

Commands:
    cat /etc/os-release; uname -m; uname -r
    git --version; python3 --version; pip3 --version; ghdl --version
    gtkwave --version; make --version; gcc --version
    powerpc64le-linux-gnu-gcc --version

Verified results:
- OS: Ubuntu 22.04.5 LTS (Jammy Jellyfish)
- Architecture: x86_64
- Kernel: 6.6.87.2-microsoft-standard-WSL2 (WSL2)
- git 2.34.1
- Python 3.10.12, pip 22.0.2
- GHDL 7.0.0-dev (6.0.0.r503.g1391e71fa) [Dunoon edition], GNAT 10.5.0, LLVM 14.0.0 backend
- GTKWave Analyzer v3.3.104
- GNU Make 4.3
- gcc 11.4.0 (Ubuntu 11.4.0-1ubuntu1~22.04.3)
- powerpc64le-linux-gnu-gcc 11.4.0 (Ubuntu 11.4.0-1ubuntu1~22.04.3)

Errors: none.
Not yet checked: pygame, cocotb, git user.name/user.email.
To verify later: GHDL dev build can analyse MicroWatt (Stage 2); POWER cross-compiler
can build MicroWatt firmware (Stage 6).

## Stage 1, Step 2: Folders and documentation files

Commands: mkdir -p ~/MicroWatt_MicroBot/{documentation,robot_peripherals/{ultrasonic_sensor,motor_driver,motor_models},firmware,testbench,simulation,visualization}
          4x cat > documentation/<file>.md << 'EOF'
          ls -R && wc -l documentation/*.md

Verified results:
- Folders: documentation, firmware, robot_peripherals/{motor_driver,motor_models,ultrasonic_sensor}, simulation, testbench, visualization
- Line counts: COMMANDS_AND_RESULTS.md 26, PROJECT_HANDOVER.md 26, PROJECT_MASTER.md 72, PROJECT_PROGRESS.md 19
Errors: none.

## Stage 1, Step 3: pygame / cocotb / git identity

Commands: python3 -c "import pygame; ..."; python3 -c "import cocotb; ..."; git config --global user.name; git config --global user.email

Verified results:
- pygame: ModuleNotFoundError (not installed)
- cocotb: 1.8.1 installed (GHDL compatibility not yet tested)
- git user.name and user.email: already configured
Errors: none (missing pygame is expected).

## Stage 1, Step 4: Install pygame

Commands: pip3 install --user pygame; python3 -c "import pygame; print('pygame', pygame.version.ver)"

Verified results:
- Installed pygame-2.6.1 (cp310 manylinux wheel)
- Import OK: pygame 2.6.1 (SDL 2.28.4, Python 3.10.12)
Errors: none.
Note: opening a pygame window under WSL2 (WSLg) is not yet tested; planned for Stage 8.

## Stage 1, Step 5: Git init

Commands: git init; printf 'microwatt/\n__pycache__/\n*.pyc\n' > .gitignore; git add .; git status --short

Verified results:
- Repository initialised at /home/hp/MicroWatt_MicroBot/.git/ (default branch: master)
- Staged: .gitignore, documentation/{COMMANDS_AND_RESULTS,PROJECT_HANDOVER,PROJECT_MASTER,PROJECT_PROGRESS}.md
- Decision: microwatt/ is git-ignored by the outer repo (it will be its own clone).
Errors: none (only the default-branch hint message).
