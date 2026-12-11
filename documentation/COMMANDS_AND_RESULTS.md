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

## Stage 1, Step 6: First commit

Commands: git add documentation/; git commit -m "Stage 1: project structure and documentation"; git log --oneline

Verified results:
- [master (root-commit) 68ae59d] 5 files changed, 189 insertions(+)
- git log: 68ae59d (HEAD -> master) Stage 1: project structure and documentation
Errors: none.
STAGE 1 COMPLETE.

## Stage 2, Step 1: Clone official MicroWatt

Commands: git clone https://github.com/antonblanchard/microwatt.git; cd microwatt; git log --oneline -1; git remote -v; ls

Verified results:
- Origin: https://github.com/antonblanchard/microwatt.git
- HEAD: f341bed ECPIX-5: Fix conflict in driving soc_rst signal (#472)
- Top-level items seen include: Makefile, README.md, microwatt.core, soc.vhdl, core_tb.vhdl,
  gpio.vhdl, syscon.vhdl, xics.vhdl, wishbone_arbiter.vhdl, wishbone_types.vhdl,
  sim_console.vhdl, sim_bram.vhdl, sim_16550_uart.vhdl, sim_pp_uart.vhdl, uart16550/,
  hello_world/, tests/, scripts/, include/, run.py
- No dedicated PWM or timer file seen by name (unconfirmed; inspect in Stage 3).
Errors: none.

## Stage 2, Step 1: Clone official MicroWatt

Commands: git clone https://github.com/antonblanchard/microwatt.git; cd microwatt; git log --oneline -1; git remote -v; ls

Verified results:
- Origin: https://github.com/antonblanchard/microwatt.git
- HEAD: f341bed ECPIX-5: Fix conflict in driving soc_rst signal (#472)
- Top-level items seen include: Makefile, README.md, microwatt.core, soc.vhdl, core_tb.vhdl,
  gpio.vhdl, syscon.vhdl, xics.vhdl, wishbone_arbiter.vhdl, wishbone_types.vhdl,
  sim_console.vhdl, sim_bram.vhdl, sim_16550_uart.vhdl, sim_pp_uart.vhdl, uart16550/,
  hello_world/, tests/, scripts/, include/, run.py
- No dedicated PWM or timer file seen by name (unconfirmed; inspect in Stage 3).
Errors: none.

## Stage 2, Step 2: README inspection

Commands: wc -l README.md; grep -n -i -E "ghdl|simulat|make|powerpc|toolchain|hello" README.md

Verified results:
- README.md has 199 lines.
- Line 10: "Simulation using ghdl" section. Line 19-22: powerpc64le toolchain, prefix powerpc64le-linux-gnu-.
- Lines 34-39: ghdl backend requirement (LLVM mentioned). Line 47: make. Line 64: main_ram.bin symlink.
- Line 193: make -j$(nproc) check.
- Not yet read in full; do not act on fragments.
Errors: none.

## Stage 2, Step 3: README simulation section (lines 10-70)

Command: sed -n '10,70p' README.md

Verified results:
- GHDL needs LLVM or gcc backend (not all distros; Debian/Ubuntu said to lack it).
- Build: `make` inside microwatt/ (DOCKER=1 / PODMAN=1 optional, not used).
- Firmware loaded via main_ram.bin symlink (MicroPython example).
- Output ended at line 70, mid-example; running instructions not yet seen.
Errors: none.

## Stage 2, Step 4: make (simulation build)

Command: make 2>&1 | tail -40

Observed (last 40 lines only): ghdl -c --std=08 -Psim-unisim ... -e dcache_tb / dmi_dtm_tb / wishbone_bram_tb / soc_reset_tb; no error text visible.
Not confirmed: exit status; whether core_tb was built (earlier output not seen).

## Stage 2, Step 5: Confirm build outputs

Commands: make > /dev/null 2>&1; echo "make exit code: $?"; find . -maxdepth 1 -type f -executable -newer README.md | sort

Verified results:
- make exit code: 0
- Executables: core_tb, dcache_tb, dmi_dtm_tb, icache_tb, run.py (pre-existing script), soc_reset_tb, wishbone_bram_tb
Errors: none.

## Stage 2, Step 6: Running instructions and test programs

Commands: sed -n '70,110p' README.md; ls hello_world; ls tests | head -30

Verified results:
- README: run with ./core_tb; firmware loaded from main_ram.bin; rest is Vivado/FuseSoC (not used).
- hello_world/: Makefile, head.S, hello_world.bin, hello_world.c, hello_world.elf, hello_world.hex, powerpc.lds
- tests/: first 30 entries are N.bin / N.out pairs (1, 10, 100, 1000, 101...110). Full listing not seen.
Errors: none.

## Stage 2, Step 6: Running instructions and test programs

Commands: sed -n '70,110p' README.md; ls hello_world; ls tests | head -30

Verified results:
- README: run with ./core_tb; firmware loaded from main_ram.bin; rest is Vivado/FuseSoC (not used).
- hello_world/: Makefile, head.S, hello_world.bin, hello_world.c, hello_world.elf, hello_world.hex, powerpc.lds
- tests/: first 30 entries are N.bin / N.out pairs (1, 10, 100, 1000, 101...110). Full listing not seen.
Errors: none.

## Stage 2, Step 7: Run core_tb with hello_world.bin

Commands: ln -sf hello_world/hello_world.bin main_ram.bin; timeout 60 ./core_tb > simulation/hello_world_run.log 2>&1

Verified results:
- main_ram.bin -> hello_world/hello_world.bin
- Exit code 124 (timeout stopped the run; expected)
- Log: 712657 lines; trace shows instruction decode/execute up to ~1539005 ns
- grep -a -i "hello": no matches (console output not yet found)
Errors: none from the simulator; output of the program still unconfirmed.

## Stage 2, Step 8: Look for console output

Commands: grep -a -v "report note" simulation/hello_world_run.log | head -20; grep -n -i -E "puts|putchar|printf|uart|poor" hello_world/hello_world.c | head -15

Verified results:
- First 20 non-"report note" lines: numeric_std metavalue warnings at 0 ms and 5 ns; core_debug.vhdl:375:13 "Assertion violation" (assertion error) at 5 ns and 15 ns.
- hello_world.c uses puts(mw_logo1), putchar(...) for git hash digits, puts("-dirty"), puts(mw_logo2), and an echo loop with putchar(c) (lines 30-50).
- Console text not found yet. Cause of assertions unconfirmed (suspected reset-time only).

## Stage 2, Step 9: Search for console text

Commands: grep -a -n -v -E "report note|assertion|numeric_std" hello_world_run.log | head -20; grep for putchar/UART in hello_world/*.c *.h; grep -rn putchar include/

Verified results:
- Leftover lines are trace lines with stray characters spliced in, e.g. "(repor t note)", "(re.port note)".
- Line 50: "Debug socket ready".
- dcache note at 8141: data=200A202020202E20 (ASCII space/newline/period pattern; suspected logo text, unconfirmed).
- include/console.h:6: int putchar(int c);  (declaration only)
- hello_world.c putchar uses at lines 37, 39, 48, 50.
Hypothesis (unconfirmed): console stdout interleaved with stderr trace.

## Stage 2, Step 10: Separate stdout and stderr

Command: timeout 30 ./core_tb > simulation/hw_stdout.log 2> simulation/hw_stderr.log

Verified results:
- Exit code 124 (timeout).
- hw_stdout.log: 352436 lines, starts with icache.vhdl "report note" lines (ROW_SIZE = 8 ...). hw_stderr.log: 10 lines (not yet read).
- Conclusion: the VHDL report trace goes to stdout. Earlier hypothesis was wrong.
- Display shows staircase indentation (cause unconfirmed).

## Stage 2, Step 11: stderr content and putchar search

Commands: cat -v simulation/hw_stderr.log; grep -rn "putchar" --include=*.c --include=*.S --include=*.h --include=Makefile . | grep -v ^./micropython | head -10

Verified results:
- hw_stderr.log (10 lines): ASCII logo, "Microwatt, it works.", "HDL Git SHA1: f341bed306a9a7", lines end with ^M (\r).
- Git SHA matches clone commit f341bed.
- putchar callers found in tests/mmu/mmu.c and tests/privileged/privileged.c; definition not found in this search.
- Console = stderr; VHDL trace = stdout.

## Stage 2, Step 12: lib/ and include/

Commands: ls lib include; grep -n -E "putchar|potato_uart|uart" lib/console.c | head -15

Verified results:
- include/: console.h io.h microwatt_soc.h ; lib/: console.c
- console.c (first 15 matches): uart_is_std, static uart_base, uart_divisor(), potato_uart_reg_read/write via readq/writeq(uart_base + offset), potato_uart_rx_empty/tx_full/read/write, offsets POTATO_CONSOLE_STATUS, POTATO_CONSOLE_RX.
- Output truncated at potato_uart_write; putchar and 16550 path not yet seen.

## Stage 2, Step 13: Memory map and io.h

Commands: cat include/microwatt_soc.h; cat include/io.h

Verified results (memory map):
- MEMORY_BASE 0x00000000, DRAM_BASE 0x40000000, BRAM_BASE 0x80000000
- SYSCON_BASE 0xc0000000, UART_BASE 0xc0002000, XICS_ICP_BASE 0xc0004000, XICS_ICS_BASE 0xc0005000
- SPI_FCTRL_BASE 0xc0006000, GPIO_BASE 0xc0007000
- DRAM_CTRL_BASE 0xc8000000, LETH_CSR_BASE 0xc8020000, LETH_SRAM_BASE 0xc8030000, LSDC_CSR_BASE 0xc8040000, LSDC2_CSR_BASE 0xc8048000
- SPI_FLASH_BASE 0xf0000000, DRAM_INIT_BASE 0xff000000
- IRQ numbers: UART0 0, ETHERNET 1, UART1 2, SDCARD 3, GPIO 4, SDCARD2 5
- SYSCON regs: SIGNATURE 0x00, INFO 0x08, BRAMINFO 0x10, DRAMINFO 0x18, CLKINFO 0x20, CTRL 0x28, GIT_INFO 0x50, CPU_CTRL 0x58, TB_CTRL 0x60 (others in file)
- Potato UART: TX 0x00, RX 0x08, STATUS 0x10 (RX_EMPTY 1, TX_EMPTY 2, RX_FULL 4, TX_FULL 8), CLOCK_DIV 0x18, IRQ_EN 0x20
- GPIO regs: DATA_OUT 0x00, DATA_IN 0x04, DIR 0x08, DATA_SET 0x10, DATA_CLR 0x14, INT_EN 0x20, INT_STAT 0x24, INT_CLR 0x30, INT_TYPE 0x34, INT_BOTH_EDGE 0x38, INT_LEVEL 0x3C
- io.h: readb/readw/readl/readq and writeb/writew/writel/writeq using lbzcix/lhzcix/lwzcix/ldcix and stbcix/sthcix/stwcix/stdcix, each preceded by sync.
Not verified: GPIO pin count, soc.vhdl address decoding, existence of any PWM/timer in VHDL.
Errors: none.

## Stage 2, Step 14: core_tb runtime options

Command: ./core_tb --help 2>&1 | head -30

Verified results (first 30 lines only):
- --stop-time=X (e.g. 1ns, no spaces), --vcd=FILENAME, --vcd-nodate, --vcd-4states
- --assert-level=LEVEL (note, warning, error, failure, none), --ieee-asserts=POLICY (enable, disable, disable-at-0), --asserts=POLICY
- --unbuffered, --no-run, --list-features, --disp-tree, -gNAME=VALUE
Errors: none.

## Stage 2, Step 15: Short waveform run

Command: ./core_tb --stop-time=100us --vcd=$HOME/MicroWatt_MicroBot/simulation/core_100us.vcd > /dev/null 2> simulation/core_100us_console.log
Verified: exit code 0; core_100us.vcd = 36 MB; header has $version GHDL v0 and $timescale 1 fs.
Not yet inspected: signals, core_100us_console.log.

## Stage 2, Step 16: GTKWave launch

Command: gtkwave core_100us.vcd &
Observed: GTKWave v3.3.104 loaded; start time [0], end time [100000000000] (=100 us at 1 fs timescale).
Warnings (harmless): dconf-WARNING (no dconf service in WSL). ps2pdf not found (PDF export only; not needed).
Not confirmed: GTKWave window visible, core_tb in SST, signals toggling, console log contents.

## Stage 2, Step 17: GTKWave view (from user screenshot)

Verified: GTKWave window opened; SST top = core_tb; soc0 children: bram, dtm, processors(0)/core (cr_file_0, dcache_0, debug_0, decode1_0, decode2_0, execute1_0, fetch1_0, icache_0, loadstore1_0, mmu_0, register_file_0, with_fpu, writeback_0), syscon0, uart0_16550, wishbone_arbiter_0, wishbone_debug, xics_icp, xics_ics. clk appended and toggles.
STAGE 2 COMPLETE.

## Stage 3, Step 1: soc.vhdl generics

Command: wc -l soc.vhdl; grep -n -i -E "gpio|generic|HAS_|NGPIO" soc.vhdl | head -40

Verified results:
- soc.vhdl is 1192 lines.
- Line 100: HAS_GPIO : boolean := false;  Line 101: NGPIO : natural := 32
- Lines 148-150: ports gpio_out, gpio_dir (out), gpio_in (in, default all '0'), each NGPIO bits.
- Other generics default false: HAS_DRAM, HAS_SPI_FLASH, HAS_LITEETH, HAS_UART1, HAS_SD_CARD, HAS_SD_CARD2, HAS_LCD. HAS_FPU and HAS_BTC default true.
- Comment line 27: 0xc0007000 GPIO controller; line 53: IRQ 4 = GPIO.
Not verified: whether core_tb sets HAS_GPIO; address decode; any PWM/timer block.

## Stage 3, Step 2: core_tb.vhdl instantiation

Command: wc -l core_tb.vhdl; grep -n -i -E "soc|generic map|=>|gpio" core_tb.vhdl; grep -l -i -E "pwm|timer" *.vhdl

Verified results:
- core_tb.vhdl: 49 lines. soc0: entity work.soc, generic map: SIM=>true, MEMORY_SIZE=>(384*1024), RAM_INIT_FILE=>"main_ram.bin", CLK_FREQ=>100000000. Ports: rst, system_clk.
- No HAS_GPIO set; no gpio ports connected.
- grep -l pwm|timer over top-level *.vhdl: no files (subfolders not searched).

## Stage 3, Step 3: GPIO wiring in soc.vhdl

Command: grep -n -i -E "SLAVE_IO_GPIO|gpio_0|HAS_GPIO|gpio_out|gpio_in|gpio_dir" soc.vhdl; grep -rl -i -E "pwm|timer" --include=*.vhdl . | head

Verified results:
- Line 749: address decode selects SLAVE_IO_GPIO. Lines 775-776, 809-810: bus routing to/from GPIO.
- Lines 1020-1033: gpio0_gen: if HAS_GPIO generate; wb_in/wb_out, gpio_in/out/dir, intr connected.
- Line 1045: int_level_in(4) <= gpio_intr.
- PWM/timer mentions only in fpga/top-antmicro-artix-dc-scm.vhdl, fpga/top-orangecrab0.2.vhdl, fpga/top-arty.vhdl (not opened).

## Stage 3, Step 4: gpio.vhdl (lines 1-120 of 166)

Command: wc -l gpio.vhdl; sed -n '1,120p' gpio.vhdl

Verified results:
- gpio.vhdl: 166 lines. Generic NGPIO=32. Ports: clk, rst, wb_in, wb_out, gpio_in, gpio_out, gpio_dir (1=output, 0=input), intr.
- gpio_out <= reg_data; gpio_dir <= reg_dirn (direction does not gate output internally).
- Registers decoded on wb_in.adr(4 downto 0), 4 bytes per reg: DATA_OUT 00000, DATA_IN 00001 (returns reg_in1), DIR 00010, DATA_SET 00100, DATA_CLR 00101, INT_EN 01000, INT_STAT 01001, INT_CLR 01100, INT_TYPE 01101, INT_BOTH_EDGE 01110, INT_LEVEL 01111.
- DATA_SET and DATA_CLR not in the read mux (read as 0).
- Read data zero-padded to bus width; reg_in0/1/2 exist (input sampling stages).
Not verified: lines 121-166 (write logic, synchroniser); readl vs readq behaviour.

## Stage 3, Step 5: gpio.vhdl lines 120-166

Command: sed -n '120,166p' gpio.vhdl

Verified results:
- Input path: reg_in0 <= gpio_in; reg_in1 <= reg_in0; reg_in2 <= reg_in1 (2-FF synchroniser, per file comment). DATA_IN reads reg_in1.
- Reset: reg_data, reg_dirn, interrupt regs = 0 (all pins inputs, outputs 0).
- Writes use wb_in.dat(NGPIO-1 downto 0): DATA_OUT replace, DIR replace, DATA_SET OR, DATA_CLR AND NOT.
- Not verified: readl/writel vs readq/writeq lane behaviour; actual bus read/write to 0xc0007000.

## Stage 3, Step 6: core_tb.vhdl in full (49 lines)

Command: cat core_tb.vhdl

Verified results:
- Libraries ieee (std_logic_1164, numeric_std), work (common, wishbone_types).
- entity core_tb (no ports); signals clk, rst : std_logic; clk_period = 10 ns.
- soc0: entity work.soc, generics SIM, MEMORY_SIZE 384*1024, RAM_INIT_FILE "main_ram.bin", CLK_FREQ 100000000; ports rst, system_clk.
- clk_process (50% duty, 10 ns), rst_process (high for 10*clk_period then low), jtag: entity work.sim_jtag.

## Stage 3, Step 7: core_tb build command

Command: touch core_tb.vhdl; make -n core_tb | grep -E "ghdl.*-e core_tb"

Verified result (single line):
ghdl -c --std=08 -Psim-unisim -Wl,sim_vhpi_c.o -Wl,sim_bram_helpers_c.o -Wl,sim_console_c.o -Wl,sim_jtag_socket_c.o
 <ordered file list: decode_types common wishbone_types fetch1 utils plrufn cache_ram icache predecode decode1 helpers insn_helpers
  control decode2 register_file cr_file crhelpers ppc_fx_insns rotator logical countbits multiply multiply-32s divider execute1
  loadstore1 mmu dcache writeback core_debug core fpu pmu bitsort wishbone_arbiter wishbone_bram_wrapper sync_fifo
  wishbone_debug_master xics syscon gpio soc spi_rxtx spi_flash_ctrl git sim_console sim_pp_uart sim_bram_helpers sim_bram
  sim_jtag_socket sim_jtag dmi_dtm_xilinx sim_16550_uart foreign_random glibc_random glibc_random_helpers (all .vhdl)> core_tb.vhdl -e core_tb
Note: touch changed only the timestamp of core_tb.vhdl (content unchanged); make will rebuild core_tb next time.
Not verified: --workdir use for a custom top level.

## Stage 3, Step 8: robot_tb.vhdl and first build

Created: testbench/robot_tb.vhdl (core_tb pattern + HAS_GPIO=>true, NGPIO=>32, gpio_out/gpio_dir/gpio_in signals; no sensor/motors yet).
Command: ghdl -c --std=08 --workdir=$HOME/MicroWatt_MicroBot/simulation/work -Psim-unisim -Wl,<4 C .o files> <ordered vhdl list> ../testbench/robot_tb.vhdl -e robot_tb
Verified results:
- ghdl exit: 0 (no errors printed)
- Executable: microwatt/robot_tb (6888024 bytes). simulation/work is EMPTY: --workdir did not place files there (location of library files unknown).
Not verified: running robot_tb; where GHDL stored library files; git cleanliness of microwatt/.

## Stage 3, Step 9: git cleanliness and relocation

Commands: git status --short (in microwatt/); mv robot_tb ~/MicroWatt_MicroBot/simulation/robot_tb
Verified: git status --short printed nothing (microwatt/ clean as far as Git reports; ignore rules not checked).
robot_tb now at simulation/robot_tb (6888024 bytes).
Note: RAM_INIT_FILE is relative ("main_ram.bin"); run from microwatt/ (unverified).

## Stage 3, Step 10: run robot_tb

Command: (from microwatt/) simulation/robot_tb --stop-time=20us --vcd=simulation/robot_20us.vcd > /dev/null 2> simulation/robot_20us_console.log
Verified: exit 0; robot_20us.vcd 7.0 MB; 16 lines mention gpio; gpio_out/gpio_dir/gpio_in [31:0] declared (twice: likely top level and soc0, unconfirmed).
VCD comments: wb_gpio_in / wb_gpio_out "not handled" (record signals not dumped).
Not verified: CPU access to GPIO (needs test firmware); robot_20us_console.log contents.

## Stage 3, Step 11: hello_world build files

Command: cat Makefile; cat powerpc.lds; head -60 head.S (in microwatt/hello_world)
Verified:
- CROSS_COMPILE default powerpc64le-linux-gnu- (host not ppc64/ppc64le).
- CFLAGS: -Os -g -Wall -std=c99 -msoft-float -mno-string -mno-multiple -mno-vsx -mno-altivec -mlittle-endian -fno-stack-protector -mstrict-align -ffreestanding -fdata-sections -ffunction-sections -I../include
- Link: ld -T powerpc.lds -o hello_world.elf hello_world.o head.o console.o; objcopy -O binary -> .bin; console.o from ../lib/console.c
- powerpc.lds: .head at 0; .text/.rodata at 0x1000; .data at 0x1800; then .bss (aligned 0x80), 0x2000 bytes stack, __stack_top.
- head.S (first 60 lines): _start at 0 does b boot_entry; MicroWatt enters LE at 0x0; boot_entry not yet seen.
Not verified: boot_entry code; linker behaviour if .text exceeds 0x800 bytes.

## Stage 3, Step 12: boot_entry and template copy

Command: sed -n '60,200p' head.S; mkdir -p firmware/gpio_test; cp head.S powerpc.lds Makefile firmware/gpio_test/
Verified:
- boot_entry: zeroes .bss with dcbz in 64-byte blocks; loads __stack_top into r1, stdu r0,-32(r1); calls main via mtctr/bctrl; then attn; b .
- Exception stubs (b .) at 0x300..0xf80.
- firmware/gpio_test/ contains Makefile head.S powerpc.lds (paths ../include ../lib ../scripts still need fixing).
Not verified: whether attn halts core_tb.

## Stage 3, Step 13: Makefile paths fixed (firmware/gpio_test)

Commands: sed -i to replace ../include, ../lib/, ../scripts/ with $(MW)/...; hello_world -> gpio_test; sed -i '1i MW ?= $(HOME)/MicroWatt_MicroBot/microwatt'
Verified (grep): line 1 MW ?= ...; CFLAGS has -I$(MW)/include; console.o from $(MW)/lib/console.c; targets gpio_test.elf/.bin/.hex; bin2hex via $(MW)/scripts.
Not verified: build itself (gpio_test.c not yet written); implicit rules for gpio_test.o and head.o.

## Stage 3, Step 14: console API

Command: cat include/console.h; sed -n '1,60p' hello_world/hello_world.c
Verified:
- console.h: console_init(void); console_set_irq_en(bool,bool); getchar(void); putchar(int); puts(const char*); strlen if !__USE_LIBC. Needs <stdbool.h> before it.
- hello_world.c: include order stdint, stdbool, console.h, io.h, microwatt_soc.h; main calls console_init(); uses readq(SYSCON_BASE + SYS_REG_GIT_INFO); infinite echo loop at end.
- No printf; hex printing must be hand-written with putchar.

## Stage 3, Step 15: first build of gpio_test (SOURCE CORRUPTED)

Verified: make gpio_test.bin ran: gcc -> gpio_test.o, head.o, console.o; ld -T powerpc.lds -> gpio_test.elf; objcopy -> gpio_test.bin (5752 bytes). Cross-compiler and Makefile work.
PROBLEM: the heredoc for gpio_test.c was corrupted by pasting (shell command text spliced into the C file; final lines missing). The binary must NOT be trusted or run.
Action: rewrite gpio_test.c alone, verify with wc -l / tail, then rebuild.

## Stage 3, Step 15b: gpio_test.c rewritten

Verified: wc -l gpio_test.c = 44; tail -8 ends with puts("GPIO TEST DONE\n"); return 0; }
Next: grep for leftover shell text, make clean, rebuild gpio_test.bin.

## Stage 3, Step 15c: clean rebuild of gpio_test

Verified: grep for shell text in gpio_test.c: no matches (exit 1). make clean; make gpio_test.bin: no warnings/errors. gpio_test.bin = 5752 bytes (same size as the earlier build; cause not investigated).

## Stage 3, Step 16: GPIO test run on simulated CPU

Commands: ln -sf ../firmware/gpio_test/gpio_test.bin main_ram.bin; simulation/robot_tb --stop-time=2ms > /dev/null 2> simulation/gpio_test_console.log
Verified console output:
GPIO TEST START / DIR = 000000ff / DATA_OUT = 000000a5 / after CLR 0x0F = 000000a0 / after SET 0x42 = 000000e2 / DATA_IN = 00000000 / GPIO TEST DONE
All values match predictions. readl/writel (32-bit) access to GPIO works.
Exit code: 1 (unexpected; suspected attn/end-of-run, NOT verified).
Note: a VCD run (simulation/gpio_test.vcd) was also made by mistake; size not checked.

## Stage 3, Step 17: exit code 1 explained

Command: robot_tb --stop-time=2ms 2>/dev/null | grep -a -v "report note" | tail -8
Verified: cr_file.vhdl:104:17 @84545ns (assertion failure): end of test -> "simulation failed" -> exit 1. Run ends when firmware executes attn after main returns. Exit 1 + "end of test" = firmware finished; exit 0 from --stop-time = firmware did not finish.
New: dcache.vhdl:976:13 @575ns (assertion error) "Assertion violation", cause unknown, run continued.
gpio_test.vcd was 30 MB; deleted.
STAGE 3 COMPLETE (GPIO reused via HAS_GPIO=>true in testbench/robot_tb.vhdl; no PWM/timer hardware).

## Stage 4, Step 1: timebase search

Command: grep timebase terms in syscon.vhdl; grep mftb in include lib hello_world
Verified: syscon.vhdl only has tb_rdp/tb_frz outputs and SYS_REG_TB_CTRL (reset 0). No mftb use in include/lib/hello_world.
Not verified: where the counter lives; tick rate; mftb in simulation.

## Stage 4, Steps 2-3: timebase test (firmware/tb_test)

Built tb_test.c (48 lines) with mftb inline asm; tb_test.bin 5648 bytes; no warnings.
Run: robot_tb --stop-time=2ms, exit code 1 (normal end of test).
Console: t0=0x4f9, t1=0x3010, t2=0x3011, t1-t0=0x2b17 (11031 ticks for 1000 volatile-loop iterations).
Verified: mftb works and counts in simulation. NOT verified: tick rate (suspected 1 tick per 10 ns clock).

## Stage 4, Steps 4-5: gpio_report in robot_tb

Added to testbench/robot_tb.vhdl: process gpio_report(gpio_out) with report "GPIO_OUT changed to " & to_hstring(gpio_out) & " at " & time'image(now).
Rebuilt robot_tb: ghdl exit 0 (to_hstring works). Stage 3 commit confirmed: 6401e53.
Run with gpio_test.bin: GPIO_OUT log: XXXXXXXX @0 fs; 00000000 @15 ns; 000000A5 @25185 ns; 000000A0 @36455 ns; 000000E2 @50725 ns.
Not verified: mftb tick rate (needs mftb reads around pin writes).

## Stage 4, Step 5b: git cleanup

Commit 2b43666 accidentally tracked build products. Appended ignore rules (firmware/*/*.o, *.elf, *.bin, *.hex, simulation/) and ran git rm --cached on the gpio_test and tb_test build files.
Verified: commit bb0d46a. git ls-files firmware lists only Makefile, head.S, powerpc.lds and .c for gpio_test and tb_test. git status clean.
Git history: bb0d46a, 2b43666, 6401e53, 68ae59d.

## Stage 4, Steps 6-7: mftb tick-rate calibration (firmware/tb_cal)

tb_cal.c (54 lines): mftb a; DATA_SET bit0; mftb b; 2000-iter volatile loop; mftb c; DATA_CLR bit0; mftb d. Built clean, tb_cal.bin 5744 bytes.
Run: robot_tb --stop-time=2ms, exit code 1 (normal end of test).
GPIO_OUT log: XXXXXXXX @0; 00000000 @15 ns; 00000001 @12565 ns; 00000000 @233075 ns.
Console: a=0x4d3 b=0x4dd c=0x5af0 d=0x5b00 c-b=0x5613 (22035).
Result: 220510 ns / ~22035-22061 ticks = ~10.0 ns per tick. VERIFIED: mftb = 1 tick per 10 ns clock (100 MHz), +/-0.2%.
Consequence: 58 us/cm = 5800 ticks/cm.
Observation: GPIO writes are posted (pin changes after the following mftb read); not investigated.

## Stage 4, Step 8: hcsr04.vhdl

Created robot_peripherals/ultrasonic_sensor/hcsr04.vhdl (37 lines). Ports: trig (in), echo (out), distance_cm (integer in).
Behaviour: trig pulse >= 10 us -> 200 us delay -> echo high for distance_cm*58 us; >400 cm -> 38 ms echo; <=0 -> no echo.
Constants (10 us, 200 us, 400 cm, 38 ms) from memory of datasheets, NOT verified.
Verified: ghdl -a --std=08 exit 0. Behaviour not yet simulated.

## Stage 4, Steps 9-10: sensor wired into robot_tb and tested (firmware/sensor_test)

robot_tb.vhdl: added signals echo_s, distance_cm (default 100); gpio_in <= (31 downto 2 => '0') & echo_s & '0'; sensor0: entity work.hcsr04 (trig=>gpio_out(0), echo=>echo_s). Rebuilt with hcsr04.vhdl in file list before robot_tb.vhdl: ghdl exit 0, robot_tb 6900800 bytes.
sensor_test.c: TRIG pulse 15 us via mftb wait (100 ticks/us), poll DATA_IN bit1, measure echo with mftb, print ticks and cm.
Run: robot_tb --stop-time=20ms, exit 1 (normal end). GPIO_OUT bit0 high @14925 ns, low @30205 ns.
Console: echo ticks = 0x8d99e (579998), distance cm = 0x63 (99). Expected 580000/100.
Conclusion: sensor chain verified to ~0.002%. Firmware must ROUND to nearest cm, not truncate.
Not yet tested: other distances, >400 cm (38 ms echo), <=0 (no echo / timeout).

## Stage 4, Step 11: configurable distance (generic DISTANCE)

robot_tb.vhdl: entity generic (DISTANCE : integer := 100); signal distance_cm : integer := DISTANCE.
Rebuilt: ghdl exit 0. Run: robot_tb -gDISTANCE=10 --stop-time=20ms with sensor_test.bin.
Console: echo ticks = 0xe291 (58001), distance cm = 0xa (10). Exit 1 (normal end).
VERIFIED: -gDISTANCE override works. Measurement error is a few ticks either way (100 cm gave 579998, 10 cm gave 58001); rounding still recommended.
Not yet tested: 30 cm, 300 cm, 450 (38 ms echo), 0 (no echo).

## Stage 4, Step 12: more distances

Full CPU (sensor_test, -gDISTANCE): 30 cm -> echo ticks 0x2a7b5 (174005), 30 cm, exit 1. 300 cm run exceeded 6 min, interrupted, no result (cause unknown).
Standalone testbench/hcsr04_tb.vhdl (no CPU): echo widths 10 cm=580 us, 30=1.74 ms, 300=17.4 ms, 450=38 ms; 0 and -5 produce no echo. All match model spec. VERIFIED.
First version of hcsr04_tb measured wrongly (sampled 1 ms after trigger); fixed with rising-edge timestamp.
Not tested: firmware TIMEOUT path on CPU; CPU runs at >=300 cm.
STAGE 4 COMPLETE (with those two items open).

## CONSOLIDATED REFERENCE (as of commit b68615a)

Environment: Ubuntu 22.04.5 on WSL2, x86_64; git 2.34.1, Python 3.10.12, GHDL 7.0.0-dev (LLVM 14), GTKWave 3.3.104, make 4.3, gcc 11.4.0, powerpc64le-linux-gnu-gcc 11.4.0, pygame 2.6.1, cocotb 1.8.1.

Memory map (include/microwatt_soc.h): SYSCON 0xc0000000, UART 0xc0002000, XICS 0xc0004000/0xc0005000, SPI ctrl 0xc0006000, GPIO 0xc0007000. GPIO regs: DATA_OUT 0x00, DATA_IN 0x04, DIR 0x08, DATA_SET 0x10, DATA_CLR 0x14.

Build robot_tb (run in microwatt/): the core_tb ghdl command from "make -n core_tb" (ghdl -c --std=08 -Psim-unisim -Wl,sim_vhpi_c.o -Wl,sim_bram_helpers_c.o -Wl,sim_console_c.o -Wl,sim_jtag_socket_c.o <ordered file list ending ...glibc_random_helpers.vhdl>) followed by ../robot_peripherals/ultrasonic_sensor/hcsr04.vhdl ../testbench/robot_tb.vhdl -e robot_tb; then mv robot_tb ../simulation/. New VHDL files go before robot_tb.vhdl in the list.
Build firmware: cd firmware/<name>; make <name>.bin (templates head.S, powerpc.lds, Makefile copied from gpio_test, names sed-replaced).
Run (from microwatt/): ln -sf ../firmware/<name>/<name>.bin main_ram.bin; ../simulation/robot_tb -gDISTANCE=N --stop-time=T 2> console.log > /dev/null
Console = stderr, VHDL trace = stdout (GPIO_OUT changes logged by gpio_report in robot_tb). Exit 1 with "end of test" = firmware finished.

Git commits: 68ae59d, 6401e53, 2b43666, bb0d46a, d344efd, b68615a.
Firmware folders: gpio_test, tb_test, tb_cal, sensor_test (sources tracked; binaries ignored).
Pitfall: long heredoc pastes were corrupted twice; paste one block at a time and check with wc -l and tail.

## Stage 5, Step 4: dc_motor standalone test (testbench/dc_motor_tb.vhdl)

Results: 2 ms fwd speed=380; 6 ms fwd 1000; 10 ms rev -980; 50 ms rev -1000; 60 ms stop 0. DONE.
VERIFIED: ramp 20 units/100 us, saturates at +/-1000, returns to 0. Off-by-one-step vs predictions explained by report and sample coinciding.
Not tested: PWM averaging/aliasing with firmware.

## Stage 5, Step 5: motors wired into robot_tb

robot_tb.vhdl: added drive_l/drive_r/speed_l/speed_r; hb_l/hb_r (hbridge), mot_l/mot_r (dc_motor); speed_report process logs "SPEED L=.. R=..".
Pins: L in1=gpio_out(2), in2=(3), en=(6); R in1=(4), in2=(5), en=(7).
Build: ghdl exit 0 with hbridge.vhdl and dc_motor.vhdl added before robot_tb.vhdl; robot_tb 6917472 bytes. Commit 8c061e2 (dc_motor).
hb_r line (76) not directly seen in grep; build succeeded.

## Stage 5, Step 6: motor_test on CPU (firmware/motor_test, waits shortened to 1 ms)

Earlier 60 ms run x2 exceeded 7 min and was interrupted (no result).
Run: robot_tb --stop-time=6ms, trace>motor_trace.log, console>motor_console.log. real 3m44.6s.
Console: MOTOR TEST START / both forward / left reverse / stop / MOTOR TEST DONE.
SPEED (sampled): 0@0; L20 R20@100us; L180 R180@900us; L20 R380@1.9ms; L0 R220@2.9ms.
VERIFIED: pin map (bits2-7), hbridge, dc_motor work from CPU firmware.
PERFORMANCE: ~37 s real per 1 ms simulated (trace suspected cause, unverified). Long scenarios impractical until trace cost is reduced.

## Stage 5, Step 7: simulation speed investigation

report statements: execute1 23, icache 23, dcache 23, register_file 6, control 4, decode1 1, decode2 1. DISABLE_FLATTEN_CORE and LOG_LENGTH are not trace switches.
robot_tb --help (lines 30-80): no option to filter report notes. --assert-level only sets stop severity.
Timing: 1 ms sim with stdout/stderr to /dev/null = 1m02s real (earlier 6 ms with files = 3m45s). Output writing is NOT clearly the bottleneck.
Conclusion: ~40-60 s real per simulated ms. Options: time-scale the sensor/world; test removing report lines in a scratch copy of the core; neither tested yet.
Git: 8c7ee67, tree clean.

## Stage 5, Step 8: scratch test removing hot report statements

In a scratch copy of the core (simulation/scratch_core, since deleted) commented out execute1.vhdl lines 810-814 and decode1.vhdl lines 668-669 (the per-instruction "execute" and "Decode" reports). Rebuilt: ghdl exit 0, robot_tb 6911688 bytes.
Timing, 1 ms simulated: 1m18s vs 1m02s for the original. No improvement.
CONCLUSION: report trace is NOT the bottleneck; cost is the CPU model itself (~40-60 s real per simulated ms).
DECISION: time-scale the world (faster sensor echo and motor ramp relative to the CPU clock); document that timing is not physical. Original microwatt/ untouched.

## Stage 5, Step 9: SCALE generic

hcsr04.vhdl and dc_motor.vhdl: added generic (SCALE : positive := 1); 10 us trigger min, 200 us delay, 58 us/cm, 38 ms timeout and the 100 us motor period are divided by SCALE.
VERIFIED: compiles; with SCALE=1 hcsr04_tb and dc_motor_tb results are identical to before.
Not tested: SCALE=100, and the generics are not yet wired into robot_tb.

## Stage 5, Step 10: SCALE test on hcsr04

Correction: the Step 9 sensor edit had NOT saved (grep SCALE found nothing); the earlier SCALE=1 sensor "pass" was against the old file. Re-saved hcsr04.vhdl (6 SCALE matches).
testbench/hcsr04_s100_tb.vhdl (generated by sed: generic map SCALE=>100, 150 ns trigger, 1 ms waits). First attempts failed with "no declaration for scale" because the file was old.
VERIFIED SCALE=100: echo widths 5.8 us (10 cm), 17.4 us (30), 174 us (300), 380 us (450); silent for 0/-5.
Pending: SCALE=1 regression of the new hcsr04; wiring SCALE into robot_tb; firmware at SCALE=100.
Regression done: hcsr04 (new, SCALE default 1) with hcsr04_tb gives 580 us, 1.74 ms, 17.4 ms, 38 ms, silent for 0/-5. PASSED.

## Git note (after Stage 5 Step 10)

Commits 79daa87 (docs, authored by user) and 2e88772 (adds microwatt as a git submodule) appeared outside the chat. Verified: submodule pinned to f341bed306a9a7281bf65200df8cc1f0a002617d; microwatt/ tree clean; .gitignore no longer lists microwatt/. Kept as is.
Cloning the project needs: git clone --recurse-submodules.
Latest commit: ad039aa.

## Stage 5, Steps 12-13: SCALE wired into robot_tb; firmware at SCALE=100

robot_tb.vhdl: generic (DISTANCE : integer := 100; SCALE : positive := 1); SCALE passed to hcsr04 and both dc_motor. Rebuilt: ghdl exit 0.
firmware/sensor_s100: copy of sensor_test with wait_ticks(15) (150 ns trigger) and distance = (width + 29) / 58 (58 ticks per cm, rounded).
Run: robot_tb -gSCALE=100 -gDISTANCE=N --stop-time=3ms.
VERIFIED: 10 cm -> 587 ticks, 10 cm; 30 cm -> 1742 ticks, 30 cm. Real time ~5 s per run (vs 3m45s for 6 ms at scale 1).
Timing is NOT physical at SCALE=100; document in final report. Not tested: motors at SCALE=100, firmware timeout path.

## Stage 5, Step 14: motor test at SCALE=100 (firmware/motor_s100, waits 30 us)

Run: robot_tb -gSCALE=100 --stop-time=3ms, real 8.0 s. Console: all 5 lines.
SPEED (first 40 lines): both ramp +20 per 1 us from 23 us; L=R=760 at 60 us; at 61 us L=740 R=780 (reversal begins).
Prediction of ~600 at phase end was wrong (start-up delay ~23 us plus puts time). Not an error.
Not yet seen: left crossing zero, stop phase. Commit of Step 13 output not confirmed.

## Stage 5, Step 15: reverse test at SCALE=100 (motor_s100, reverse wait 100 us)

Run: robot_tb -gSCALE=100 --stop-time=3ms, real 11.5 s. Console: all 5 lines.
SPEED: L 700 -> 100 @91us -> -100 @101us -> -900 @141us; R=1000 saturated; stop phase both ramp toward 0 (L -300, R 300 @198us). min L speed = -1000.
VERIFIED: forward, reverse through zero, independent left/right, stop, all driven by CPU firmware via GPIO bits 2-7 at SCALE=100.
Not seen: final settle to 0. Not tested: PWM aliasing, firmware TIMEOUT path.
STAGE 5 COMPLETE. Git: a9d41ea; motor_s100 and docs uncommitted until next commit.

## Stage 6, Step 1: robot_model.vhdl (robot_peripherals/robot_model)

Differential-drive model: inputs speed_l/speed_r (-1000..1000), outputs x_mm, y_mm, theta (rad, CCW+). 300 mm/s at 1000, wheel base 100 mm, step 100 us / SCALE (DT = 0.0001 robot-s).
Standalone testbench/robot_model_tb.vhdl: forward 1 s -> x=300 mm, y=0, heading 0; spin (L=-1000,R=1000) 0.2618 s -> heading 90.0 deg, position unchanged; forward 1 s -> (300, 300) mm. VERIFIED at SCALE=1.
Not tested: SCALE=100, wiring into robot_tb, logging for the visualiser.

## Stage 6, Steps 2-3: robot_model wired into robot_tb, POSE log

robot_tb.vhdl: signals x_mm,y_mm,theta; model0 (robot_model, SCALE); pose_log process every 100 us/SCALE:
 "POSE t_us=<robot us> x=<tenths mm> y=<tenths mm> th=<milli-rad> L=<speed> R=<speed> d=<cm>"
t_us = sim_ns * SCALE / 1000. Run: robot_tb -gSCALE=100 --stop-time=3ms with motor_s100.bin, real 11.7 s, 203 POSE lines.
VERIFIED: motor speeds from CPU firmware drive the pose model; x grows forward, th grows when left reverses.
Extract log: grep -a POSE trace | sed 's/.*note): //'

## Stage 6, Step 4: robot firmware (firmware/robot/robot.c, 106 lines)

First link failed: .bss overlapped .eh_frame (text grew past 0x1800). Fix in firmware/robot only: CFLAGS += -fno-asynchronous-unwind-tables -fno-unwind-tables; powerpc.lds .data moved 0x1800 -> 0x3000. robot.bin 5908 bytes.
Logic: trigger 15 ticks, echo timeout 1000 ticks rise / 25000 ticks width, cm=(ticks+29)/58; invalid->stop; >30 forward; 16-30 slow (enable alternate passes); <=15 spin left; 6 passes then motors off.
Run: robot_tb -gSCALE=100 -gDISTANCE=N --stop-time=2ms. VERIFIED: 50 -> FORWARD x6; 20 -> SLOW off/on alternating; 10 -> TURN x6; 0 -> d=-1 STOP (invalid) x6.
Not tested: 15/16/30/31 cm boundaries, motor speeds/pose for these runs, PWM averaging.
Next: Step 5 distance from pose and wall in VHDL.

## CONSOLIDATED REFERENCE (Stage 6 Step 4 verified; Step 5 in progress)

Environment: Ubuntu 22.04.5 WSL2 x86_64; git 2.34.1, Python 3.10.12, GHDL 7.0.0-dev (LLVM 14), GTKWave 3.3.104, make 4.3, powerpc64le-linux-gnu-gcc 11.4.0, pygame 2.6.1, cocotb 1.8.1.
Memory map: SYSCON 0xc0000000, UART 0xc0002000, GPIO 0xc0007000 (DATA_OUT 0x00, DATA_IN 0x04, DIR 0x08, DATA_SET 0x10, DATA_CLR 0x14). Clock 100 MHz; mftb 1 tick = 10 ns.
Console = stderr, VHDL trace = stdout. Exit code 1 with "end of test" = firmware returned from main normally. Exit 0 from --stop-time = firmware did not finish.

Build robot_tb (run in microwatt/), then mv robot_tb ../simulation/:
ghdl -c --std=08 -Psim-unisim -Wl,sim_vhpi_c.o -Wl,sim_bram_helpers_c.o -Wl,sim_console_c.o -Wl,sim_jtag_socket_c.o decode_types.vhdl common.vhdl wishbone_types.vhdl fetch1.vhdl utils.vhdl plrufn.vhdl cache_ram.vhdl icache.vhdl predecode.vhdl decode1.vhdl helpers.vhdl insn_helpers.vhdl control.vhdl decode2.vhdl register_file.vhdl cr_file.vhdl crhelpers.vhdl ppc_fx_insns.vhdl rotator.vhdl logical.vhdl countbits.vhdl multiply.vhdl multiply-32s.vhdl divider.vhdl execute1.vhdl loadstore1.vhdl mmu.vhdl dcache.vhdl writeback.vhdl core_debug.vhdl core.vhdl fpu.vhdl pmu.vhdl bitsort.vhdl wishbone_arbiter.vhdl wishbone_bram_wrapper.vhdl sync_fifo.vhdl wishbone_debug_master.vhdl xics.vhdl syscon.vhdl gpio.vhdl soc.vhdl spi_rxtx.vhdl spi_flash_ctrl.vhdl git.vhdl sim_console.vhdl sim_pp_uart.vhdl sim_bram_helpers.vhdl sim_bram.vhdl sim_jtag_socket.vhdl sim_jtag.vhdl dmi_dtm_xilinx.vhdl sim_16550_uart.vhdl foreign_random.vhdl glibc_random.vhdl glibc_random_helpers.vhdl ../robot_peripherals/ultrasonic_sensor/hcsr04.vhdl ../robot_peripherals/motor_driver/hbridge.vhdl ../robot_peripherals/motor_models/dc_motor.vhdl ../robot_peripherals/robot_model/robot_model.vhdl ../testbench/robot_tb.vhdl -e robot_tb
New VHDL files go before ../testbench/robot_tb.vhdl.

Build firmware: cd firmware/<name>; make <name>.bin. New firmware folder: copy head.S, powerpc.lds, Makefile from an existing one and sed the name. If link fails with .bss/.eh_frame overlap, firmware/robot's fix is CFLAGS += -fno-asynchronous-unwind-tables -fno-unwind-tables and .data at 0x3000 in powerpc.lds.
Run (from microwatt/): ln -sf ../firmware/<name>/<name>.bin main_ram.bin; ../simulation/robot_tb -gSCALE=100 -gDISTANCE=N --stop-time=T. main_ram.bin currently points to firmware/robot/robot.bin.
Speed: about 40-60 s real per simulated ms at SCALE 1; SCALE 100 runs take 5-15 s for 2-3 ms. Removing the per-instruction report lines did NOT speed it up (tested in a scratch copy, deleted).

Standalone tests (run with ghdl -a/-e --workdir=/tmp; rm -f /tmp/work-obj08.cf first): testbench/hcsr04_tb.vhdl, hcsr04_s100_tb.vhdl, hbridge_tb.vhdl, dc_motor_tb.vhdl, robot_model_tb.vhdl.

Models: hcsr04 (generic SCALE; ports trig, echo, distance_cm), hbridge (in1,in2,en -> drive -1/0/+1), dc_motor (generic SCALE; speed ramps 20 units per 100 us/SCALE, -1000..1000), robot_model (generic SCALE; 300 mm/s at speed 1000, wheel base 100 mm; x_mm, y_mm, theta rad).
POSE log line format: POSE t_us=<robot us> x=<tenths mm> y=<tenths mm> th=<milli-rad> L=<speed> R=<speed> d=<cm>. Extract: grep -a POSE trace | sed 's/.*note): //'. One line per 100 us/SCALE of sim time.
Firmware robot.c: trigger 15 ticks, echo timeouts 1000/25000 ticks, cm=(ticks+29)/58 at SCALE 100, GPIO DIR 0xFD.

Pitfalls seen: long heredoc pastes truncated twice; the Step 9 hcsr04 edit never saved (check with grep); sed patterns that guess text often miss (check with grep before building); git submodule for microwatt was added (clone with --recurse-submodules).
Git commits known: 68ae59d, 6401e53, 2b43666, bb0d46a, d344efd, b68615a, c1e0fbc, 169252a, 8c061e2, 8c7ee67, ad039aa, a9d41ea, 2b343e6, c89813e (later ones unconfirmed).

## Stage 6, Step 5c: first wall run (robot.c 400 passes, print on change)

robot_tb -gSCALE=100 -gWALL_MM=600 --stop-time=6ms: real 5m22s, ended by stop time (no ROBOT DONE). 6000 POSE lines.
Closed loop VERIFIED: d=60 FORWARD, motors to 1000, x grew to 157 (tenths mm), d fell 60->58.
Robot moved only ~16 mm in 600 robot-ms (300 mm/s physical speed); wall 600 mm unreachable. Cost ~54 s real per simulated ms.
Plan: add GAIN generic (velocity multiplier) to robot_model/robot_tb; document that speed is exaggerated.

## Stage 6, Step 5e: wall run with GAIN=100

Rebuilt with GAIN generic: ghdl exit 0. Run: robot_tb -gSCALE=100 -gGAIN=100 -gWALL_MM=600 --stop-time=2ms, real 1m55s.
Console: d=60 FORWARD, d=27 SLOW on, d=12 TURN, then alternating d=400 FORWARD / d=1 TURN.
POSE: x 22 -> 4905 (tenths mm), d 60,58,53,47,41,35,29,23,17,11 at 2 ms steps. Closed loop and all three policy zones VERIFIED on CPU.
PROBLEM (suspected, unverified): GAIN also scales turn rate, so heading flips past 90 deg each pass; wall_proc clamps give 400/1. Proposed fix: apply GAIN to forward velocity only.

## Stage 6, Step 5g: GAIN on forward speed only

robot_model.vhdl: VMAX back to 300.0; v := (vl + vr) / 2.0 * real(GAIN); w unchanged (physical turn rate).
Regression at GAIN=1: robot_model_tb gives x=3000 y=0 h=0; x=3000 y=0 h=900; x=3000 y=3000 h=900. PASSED.
Earlier wall run (GAIN scaled turn too): robot drove through the wall (x=6255 > 6000), heading flipped, d=400/1 alternation.
Not tested: GAIN=100 on CPU after this fix; wall stop (next).

## Stage 6, Step 5h: wall stop (robot_model WALL_MM, GAIN on forward speed only)

robot_model.vhdl: generic WALL_MM; after x update: if WALL_MM>0 and x > WALL_MM-50 then x := WALL_MM-50. robot_tb model0 maps WALL_MM (first sed missed because the line had "GAIN => GAIN" with a space; fixed with line-numbered sed).
Run: robot_tb -gSCALE=100 -gGAIN=100 -gWALL_MM=600 --stop-time=2ms, real 2m04s, ghdl exit 0.
Console: d=60 FORWARD, d=27 SLOW on, d=12 TURN (no 400/1 flip-flop).
POSE: x stops at 5500 (tenths mm) from 27 us; d 23,20,17,14,11,8,6 then 5; L ramps 900 -> -1000 with R=1000; th rises slowly (57 milli-rad at 39 us).
VERIFIED: closed loop, all three zones, wall stop, physical turn rate.
Not shown: robot clearing the wall and resuming FORWARD (needs longer run).

## CONSOLIDATED REFERENCE (as of Stage 6 Step 5h)

Environment: Ubuntu 22.04.5 WSL2 x86_64; git 2.34.1, Python 3.10.12, GHDL 7.0.0-dev (LLVM 14), GTKWave 3.3.104, powerpc64le-linux-gnu-gcc 11.4.0, pygame 2.6.1, cocotb 1.8.1.
GPIO 0xc0007000: DATA_OUT 0x00, DATA_IN 0x04, DIR 0x08, DATA_SET 0x10, DATA_CLR 0x14. Clock 100 MHz; mftb 1 tick = 10 ns.
Console = stderr; VHDL trace (POSE, SPEED, GPIO_OUT lines) = stdout. Exit 1 with "end of test" = firmware returned from main; exit 0 from --stop-time = not finished.

Build robot_tb (run in microwatt/, then mv robot_tb ../simulation/): the core_tb ghdl command (ghdl -c --std=08 -Psim-unisim -Wl,sim_vhpi_c.o -Wl,sim_bram_helpers_c.o -Wl,sim_console_c.o -Wl,sim_jtag_socket_c.o + ordered core file list ending glibc_random_helpers.vhdl) followed by ../robot_peripherals/ultrasonic_sensor/hcsr04.vhdl ../robot_peripherals/motor_driver/hbridge.vhdl ../robot_peripherals/motor_models/dc_motor.vhdl ../robot_peripherals/robot_model/robot_model.vhdl ../testbench/robot_tb.vhdl -e robot_tb. The full command is in the earlier "Stage 3 Step 7" section of this file. New VHDL files go before robot_tb.vhdl.
Firmware: cd firmware/<name>; make <name>.bin. New folder: copy head.S, powerpc.lds, Makefile, sed the name. firmware/robot needs CFLAGS -fno-asynchronous-unwind-tables -fno-unwind-tables and .data at 0x3000 in powerpc.lds (else .bss/.eh_frame overlap).
Run from microwatt/: ln -sf ../firmware/robot/robot.bin main_ram.bin; ../simulation/robot_tb -gSCALE=100 -gGAIN=100 -gWALL_MM=600 -gDISTANCE=N --stop-time=2ms. main_ram.bin currently -> firmware/robot/robot.bin. Real time about 1 min per simulated ms with the CPU running; SCALE=100 sensor-only runs take 5-15 s.
POSE line: POSE t_us=<robot us> x=<tenths mm> y=<tenths mm> th=<milli-rad> L=<speed> R=<speed> d=<cm>. Extract: grep -a POSE trace | sed 's/.*note): //'.
Standalone tests (ghdl -a/-e --workdir=/tmp, rm -f /tmp/work-obj08.cf first): testbench/hcsr04_tb, hcsr04_s100_tb, hbridge_tb, dc_motor_tb, robot_model_tb. All passed (robot_model_tb re-passed after GAIN change).
Generics: robot_tb (DISTANCE, SCALE, WALL_MM, GAIN); hcsr04 (SCALE); dc_motor (SCALE); robot_model (SCALE, GAIN, WALL_MM).
Pitfalls: long heredocs truncated; always verify edits with grep (sed text guesses missed: "entity work.hcsr04", "GAIN => GAIN" spacing); logs in simulation/ get overwritten by later runs.
Git: microwatt is a submodule (clone with --recurse-submodules). Known commits: 68ae59d, 6401e53, bb0d46a, b68615a, c1e0fbc, 8c7ee67, ad039aa, a9d41ea, c89813e, 51208c5, d825698, 553b391.

## Stage 6, Step 6: TURN_GAIN and full avoidance cycle

robot_model/robot_tb: generic TURN_GAIN (default 1); w := (vr - vl)/WHEEL*real(TURN_GAIN). Regression at 1 passed (300 mm, 90.0 deg, (300,300)). Rebuild ghdl exit 0.
Run: robot_tb -gSCALE=100 -gGAIN=100 -gTURN_GAIN=10 -gWALL_MM=600 --stop-time=4ms, real 3m28s.
Console: d=60 FORWARD, d=27 SLOW on, d=12 TURN, d=23 SLOW off, d=400 FORWARD.
POSE: x holds 5500, y 73, th 18 -> 1539 milli-rad (~88 deg), d 5 -> 46 -> 400 as heading turns away; motors ease off at ~54 us.
VERIFIED: approach, slow, stop at wall, turn, clear, resume FORWARD decision, all by CPU firmware.
Not seen: robot driving away after the final FORWARD (run ended). All speed/turn/time accelerated (GAIN 100, TURN_GAIN 10, SCALE 100).

## Stage 7, Step 1: saved run1 (robot_tb -gSCALE=100 -gGAIN=100 -gTURN_GAIN=10 -gWALL_MM=600 --stop-time=4ms, robot.bin)

simulation/run1_trace.log (2318530 lines), run1_console.log (7 lines), run1_pose.txt (4000 POSE lines, t_us 100..400000).
Last POSE: t_us=400000 x=2532 y=95172 th=1602 L=1000 R=1000 d=400. VERIFIED: robot drives away along +y after the turn.
simulation/ is git-ignored; files live on disk only. Exit code of this run not recorded.

## Stage 8, Steps 1-2: Pygame and viewer

window_test.py: pygame driver x11 under WSLg, "window test done".
visualization/viewer.py (56 lines): reads simulation/run1_pose.txt, draws robot, wall at x=600 mm, trail and panel (display only; no control logic). py_compile 0; prints "loaded 4000 pose lines"; exits normally.
Not confirmed: what the window looked like (user has not described it). Replay 20 log lines per frame at 60 fps (~3.5 s).

## Stage 8, Step 3: slower replay

viewer.py line 30 changed to i = min(i + 4, ...) (about 17 s replay). Ran without error, "loaded 4000 pose lines".
Window appearance NOT yet confirmed by user. Expected final panel: x~253 mm, y~9517 mm, heading~92 deg, L=R=1000, d=400.

## Stage 8, Step 4: screenshots (visualization/viewer_shots.py, copy of viewer.py with image save after flip)

Saved at log indices 1000, 2700, 3500, 3996: simulation/shot_1000.png (12602 B), shot_2700.png (13305), shot_3500.png (13388), shot_3996.png (13670). py_compile 0.
Image content NOT yet checked by assistant; awaiting user upload/description.

## Stage 8, Step 4: screenshots (visualization/viewer_shots.py, copy of viewer.py with image save after flip)

Saved at log indices 1000, 2700, 3500, 3996: simulation/shot_1000.png (12602 B), shot_2700.png (13305), shot_3500.png (13388), shot_3996.png (13670). py_compile 0.
Image content NOT yet checked by assistant; awaiting user upload/description.

## Stage 8, Step 4 result: screenshots viewed
shot_1000/2700/3500/3996 panels: t=100.1/270.1/350.1/399.7 ms; x=534/375/300/253 mm; y=525/5622/8021/9508 mm; heading 92 deg; L=R=1000; d=400.
Final frame matches log (x 253, y ~9517, heading 92). Viewer rendering VERIFIED. Indices chosen were after the turn (line N = N*100 robot us); approach/turn frames need indices ~100-540.

## Stage 8, Step 4b: run1_pose.txt was regenerated
run1_pose.txt now 3500 lines (15:52 today); run1_trace.log 193 MB. Original 4000-line run overwritten. Lines 100/260/400/540 identical to the verified run (x=706 d=53; x=5473 d=6; x=5500 th=627; th=1467 d=46), so approach/turn frames are valid. Copy kept as run1b_pose_3500.txt. Lesson: name each run's logs uniquely.

## Stage 8, Step 4c: what the regenerated run was
run1_pose.txt (3500 lines) last line: t_us=350000 x=3000 y=80179 th=1602 L=R=1000 d=400. wall_console.log: same five decisions (FORWARD, SLOW on, TURN, SLOW off, FORWARD). Likely the same scenario stopped at 3.5 ms (command not seen). Early lines match the 4 ms run; drive-away behaviour confirmed again.

## Stage 8 complete: viewer frames checked
approach_100/260/400/540 panels: t=10.1/26.1/40.1/54.1 ms; x=74/550/550/550 mm; heading 0/0/36/84 deg; L,R=1000,1000 / 680,1000 / -1000,1000 / -920,920; d=53/5/6/48. All match log lines (viewer picks nearest row, step 4).
Shown: approach, stop at wall (x=550), pivot, clear, drive away (shot_* frames: heading 92, d=400, y up to 9508 mm).
STAGE 8 VERIFIED. Viewer is display only. Copies in Desktop/microbot_shots.

## Stage 9, Step 1: boundary tests (robot.bin, -gSCALE=100 -gDISTANCE=N --stop-time=1ms)
15 -> d=15 TURN; 16 -> SLOW off/on/off; 30 -> SLOW off/on/off; 31 -> d=31 FORWARD. VERIFIED. Measured distances exact; print-on-change explains single lines.

## Stage 9, Step 2: slow-mode averaging (robot.bin, -gSCALE=100 -gDISTANCE=20 --stop-time=2ms)
SPEED (every 15th line): L=R sawtooth 20,280,580,880,620,320,20,... period ~91 us sim. Not averaged: swings ~0..900 (mean ~half speed). Cause: one firmware pass (~45 us) is long vs ramp 20 units/us. Characterised, not changed.
Possible improvements (untested): shorter duty period in firmware, or slower motor ramp.

## Stage 9, Step 3: start-up assertions (verified)
core_debug.vhdl:375 = assert not is_X(addr) in select_dword; dcache.vhdl:976 area = assert not is_X(r1.store_index/row/way) during reload.
Count over 1 ms (-gSCALE=100 -gDISTANCE=31): line 375 at 5, 15, 25 ns; line 976 at 575 ns; nothing later. Start-up artefacts (undefined signals before reset settles); not traced further.

## Stage 10, Step 1: final named run
robot_tb -gSCALE=100 -gGAIN=100 -gTURN_GAIN=10 -gWALL_MM=600 --stop-time=4ms, real 4m09s. Files (write-protected): simulation/final_trace.log, final_console.log, final_pose.txt (4000 POSE lines).
Console: d=60 FORWARD, d=27 SLOW on, d=12 TURN, d=23 SLOW off, d=400 FORWARD (same as earlier run).
Replay: cd visualization && python3 viewer.py ../simulation/final_pose.txt

## OAR update, Step 2: robot_model.vhdl arena (WALL_MM replaced by ARENA_MM)
Square arena, walls at x,y = +/-ARENA_MM, robot clamped 50 mm inside, 0 = none. GAIN forward only, TURN_GAIN turn only (unchanged).
Standalone: no arena x=3000/heading 900/(3000,3000) unchanged; ARENA_MM=200 gives x=1500, heading 900, (1500,1500). VERIFIED.
testbench/robot_arena_tb.vhdl added. robot_tb.vhdl still uses WALL_MM, so CPU build fails until Step 3.

## OAR update, Step 3: robot_tb.vhdl arena ray-cast + cm output
WALL_MM replaced by ARENA_MM (generic + model0). wall_proc ray-casts to nearest of 4 walls (cm, clamp 1..400). POSE format now: POSE t_us= x_cm= y_cm= th= L= R= d_cm= (cm with 2 decimals via fmt2).
Run (old robot.c): -gSCALE=100 -gGAIN=100 -gTURN_GAIN=10 -gARENA_MM=1000 --stop-time=1ms, real 1m10s.
VERIFIED: x_cm 0.00 -> 28.65, d_cm 100 -> 72 (one-step lag ~0.3 cm). Not seen: wall contact, other walls.

## OAR update, Step 4: robot.c state machine (FORWARD -> STOP x4 passes -> TURN RIGHT L=+1,R=-1 until d>45 -> FORWARD), no SLOW, for(;;)
Thresholds: OBSTACLE_CM 30, CLEAR_CM 45. Console prints "d=NN cm <action>" on change.
Run: -gSCALE=100 -gGAIN=100 -gTURN_GAIN=10 -gARENA_MM=1000 --stop-time=2ms, real 2m35s, 2000 POSE lines (oar_pose.txt, oar_console.log).
Console: d=100 FORWARD; d=24 STOP; d=12 TURN RIGHT; d=101 FORWARD; d=23 STOP; d=11 TURN RIGHT; d=60 FORWARD.
POSE: x_cm 4.68 -> 76.35 (d_cm 96 -> 24); stops at x_cm 88.50, d_cm 12 (coasting after stop); turn th 0 -> -465 milli-rad (clockwise) with L=1000 R=-1000. VERIFIED two obstacle cycles.
Not tested: corners, continuous run without --stop-time, viewer update (cm HUD, arena, live follow).

## OAR Step 4b: full 2 ms path (oar_pose.txt, 2000 lines, 200 robot-ms)
Three cycles: stop at (88.50, 0) d=12; right turn to th=-2130 (-122 deg); drive to (32.67,-90.64) d=11; second stop; right turn to th=-3504 (-200 deg); drive toward -x wall (x=-62.79 d=40 at 200 ms). Turn is clockwise (L=1000 R=-1000). Corrections: first turn ends at -122 deg, not -90; d=60 was the instant d crossed 45.
Not seen: third stop, corners, run without --stop-time.

## Continuous random-obstacle mode (robot_tb.vhdl: RANDOM_OBS, SEED generics; OBS log lines)
Obstacle = disk r=10 cm (sensor treats 16 cm incl. robot half-width); spawns 70-130 cm ahead, +/-5 cm lateral, when nothing within 150 cm; 6 slots; deterministic seed (default 7).
2 ms test (-gSCALE=100 -gGAIN=100 -gTURN_GAIN=10 -gRANDOM_OBS=1, 2m32s): 2000 POSE, 11 OBS. Console: three cycles FORWARD -> STOP -> TURN RIGHT (d=114/18/7, 80/27/14, 82/26/13 cm). No SLOW, no no-echo.
FLAW: OBS spawned in clusters during turns (72.4-85.5 ms: 5 slots; 129-144 ms: 5 more), reading from timestamps. Fix: spawn only when abs(speed_l-speed_r) < 100.
Continuous run (no --stop-time) issued; output not yet inspected. viewer.py update (OBS, live) not yet verified.

## Random obstacles: spawn fix verified (spawn only when abs(speed_l-speed_r) < 100)
2 ms run (-gSCALE=100 -gGAIN=100 -gTURN_GAIN=10 -gRANDOM_OBS=1, 1m48s): 2000 POSE, 3 OBS at 0.1, 107.1, 195.1 ms (was 11 in clusters).
Console: d=114 FORWARD; d=18 STOP; d=7 TURN RIGHT; d=400 FORWARD; d=21 STOP; d=10 TURN RIGHT; d=400 FORWARD. One obstacle per avoidance cycle. VERIFIED for ~2 cycles.
New message "Failed to bind debug socket !": probable leftover robot_tb process holding the JTAG socket (unverified; check ps).
Continuous run (--unbuffered) still to be tested. viewer.py not yet verified.

## Continuous run (no --stop-time, robot_tb --unbuffered ... | grep --line-buffered | sed -u > live_pose.txt)
Checks at three moments: 216 / 399 / 547 lines; last t_us 21500 / 39800 / 54600 us. Last line: x_cm=107.70 L=R=0 d_cm=7 (first stop; obstacle at x=129.90). File grows without a stop time. Earlier empty file was block buffering; --unbuffered fixed it.
"Failed to bind debug socket !" still printed at start of live_console.log; cause unconfirmed (ps check not seen).
visualization/viewer.py rewritten (viewer_arena.py = previous): reads POSE + OBS lines, centimetres, camera follows robot, grid, orange obstacle discs r=10 cm, --live follows file. Viewer not yet confirmed by user.

## Continuous random-obstacle run, stopped by Ctrl+C
live_pose.txt: 5560 lines (5555 POSE + 5 OBS), last t_us=555500, x_cm=107.85 y_cm=-73.80 th=-14256 L=R=0 d_cm=14. Console tail: four repeats of d=400 FORWARD -> d=25..27 STOP -> d=13..14 TURN RIGHT (one turn started at d=3). No SLOW. File rate ~1000 lines/min (earlier estimate of 80/min was wrong).
VERIFIED: continuous run with no --stop-time; repeated STOP -> TURN RIGHT -> FORWARD cycles by firmware.
Not confirmed: viewer output, "Failed to bind debug socket" cause, min d_cm over run.

## Continuous run checks (live_pose.txt)
OBS: 5 (t_us 100, 107100, 195100, 278300, 369700). TURN RIGHT console lines: 6 (one more than OBS; cause not traced, old obstacles persist in 6 slots). no-echo lines: 0. Minimum d_cm: 3.
viewer.py (126 lines): compile 0, ARENA|WALL count 0. Replay "loaded 5555 pose lines, 5 obstacles"; wrote simulation/rnd_shot_300/1500/3000/5000.png (18-22 KB), copied to Desktop/microbot_shots. Image content NOT yet checked.
ps showed 1 robot_tb process still running after the run; possible orphan holding the JTAG socket (unverified).

## Viewer replay frames checked (rnd_shot_300/1500/3000/5000)
Panels: t=30.1/150.1/300.1/500.1 ms; x=56.25/44.84/93.33/114.34 cm; y=0/-55.21/-55.47/-12.98; heading 0/-153/-77/-21 deg; d=58/10/33/400 cm; obstacles 1/2/4/5. Disc positions match OBS lines by arithmetic; gap in frame 1 matches d=58. Replay VERIFIED. --live mode not yet tested.
ps: robot_tb pid 13152 state T (suspended by Ctrl+Z, old --stop-time=60ms run). pkill (SIGTERM) did not remove it; use pkill -9. Suspected holder of the JTAG socket ("Failed to bind debug socket"), unverified.

## Second machine (oa-Latitude-E7470, /home/oa/MicroWatt_MicroBot): OAR boundary tests
GHDL 4.1.0 (gcc backend), gcc 13.3.0. make exit 0, hello_world OK, robot_tb ghdl exit 0, robot.bin 5792 B (RWX linker warning, harmless).
Run from microwatt/ with -gSCALE=100 --stop-time=1ms: DISTANCE 0 -> d=-1 cm STOP (no echo); 30 -> STOP then TURN RIGHT; 31 -> FORWARD; 46 -> FORWARD. VERIFIED.
robot_tb must run from microwatt/ (relative main_ram.bin).

## Second machine (oa-Latitude-E7470, /home/oa/MicroWatt_MicroBot): OAR boundary tests
GHDL 4.1.0 (gcc backend), gcc 13.3.0. make exit 0, hello_world OK, robot_tb ghdl exit 0, robot.bin 5792 B (RWX linker warning, harmless).
Run from microwatt/ with -gSCALE=100 --stop-time=1ms: DISTANCE 0 -> d=-1 cm STOP (no echo); 30 -> STOP then TURN RIGHT; 31 -> FORWARD; 46 -> FORWARD. VERIFIED.
robot_tb must run from microwatt/ (relative main_ram.bin).

## Arty A7 groundwork (second machine)
Vivado not installed (not on PATH; no /tools/Xilinx or /opt/Xilinx).
microwatt/fpga/top-arty.vhdl: CLK_FREQUENCY 100000000, HAS_GPIO true, NGPIO 32, UART_IS_16550 false, HAS_UART1 true; gpio_in/out/dir declared as internal signals (lines 262-264). microwatt.core has targets arty_a7-35, arty_a7-35-nodram, arty_a7-100-nodram (line 321). Where GPIO connects to pins: not yet read.

## Arty pin plan: PIN_BASE (second machine)
top-arty.vhdl maps GPIO bits 24-31 to Pmod JB pins 1,2,3,4,7,8,9,10 (tri-state under gpio_dir; constrained in arty_a7.xdc: E15 E16 D15 C15 J17 J18 K15 J15). Bits 0-8 drive RGB LEDs, 10-17 are buttons/switches. JA/JC/JD constraints are commented out.
robot.c: PIN_BASE macro (default 0). robot_tb.vhdl: PIN_BASE generic (default 0) with generate block for gpio_in.
Pin map on JB: TRIG bit24/pin1, ECHO bit25/pin2, L_IN1 26/3, L_IN2 27/4, R_IN1 28/7, R_IN2 29/8, L_EN 30/9, R_EN 31/10.
Simulation: A (default fw+tb) d=31 FORWARD; B (PIN_BASE=24 fw + -gPIN_BASE=24) d=31 FORWARD; C (PIN_BASE=24 fw, default tb) d=-1 STOP (no echo). VERIFIED.
Not verified: Digilent Pmod pin numbering, JB electrical behaviour on the board.

## Real-time firmware constants: TPUS, LOOP_TICKS (second machine)
robot.c: TPUS (ticks per us, default 1) scales trigger (15*TPUS), echo-start timeout (1000*TPUS), echo-width limit (25000*TPUS) and cm conversion ((w+29*TPUS)/(58*TPUS)); LOOP_TICKS (default 2000) sets the pause between readings.
Default build, SCALE=100, 31 cm: d=31 cm FORWARD (unchanged). Build -DTPUS=100 -DLOOP_TICKS=2000, -gSCALE=1 -gDISTANCE=10 --stop-time=2ms: ROBOT START, d=10 cm STOP. VERIFIED against the sensor model (constants from memory, not a datasheet).

## Board configuration in simulation + startup delay (second machine)
-DPIN_BASE=24 -DTPUS=100 -DLOOP_TICKS=2000, -gSCALE=1 -gDISTANCE=31 -gPIN_BASE=24 --stop-time=3ms: ROBOT START, d=31 cm FORWARD. VERIFIED.
-DSTARTUP_MS=1 added (motors(0) then wait): first TRIG (GPIO_OUT 01000000) at 1018.7 us, falls at 1034.0 us (15.3 us pulse). VERIFIED.
Mistake: make clean was run inside microwatt/ (upstream tree), deleting core_tb, sim_*_c.o and git.vhdl; recovered with make in microwatt/. Firmware builds must run in firmware/robot/.
Board build (not yet verified on hardware): make robot.bin CPPFLAGS="-DPIN_BASE=24 -DTPUS=100 -DLOOP_TICKS=6000000 -DSTARTUP_MS=3000"

## FuseSoC setup (second machine)
fusesoc 2.4.7: no "init" command; "fetch uart16550" fails (not needed). microwatt.core line 140 depends on :microwatt:uart16550 (bundled). 
fusesoc library add microwatt /home/oa/MicroWatt_MicroBot/microwatt in /home/oa/MicroWatt_MicroBot/fpga_build.
Setup-only run OK: fusesoc run --setup --target=arty_a7-100-nodram microwatt --memory_size=16384 --ram_init_file=.../hello_world/hello_world.hex -> build/microwatt_0.
Full build with --build not yet confirmed.

## Stock bitstream build (second machine) - CORRECTION and result
Full build WITH fusesoc run --build --target=arty_a7-100-nodram microwatt --memory_size=16384 --ram_init_file=.../hello_world/hello_world.hex: build exit 0, Bitgen Completed Successfully, 0 errors, 24 warnings, 19 critical warnings (not yet read). Bitstream: fpga_build/build/microwatt_0/arty_a7-100-nodram-vivado/microwatt_0.runs/impl_1/toplevel.bit (and microwatt_0.bit). Implementation about 11 min. Not yet loaded onto the board.
(The earlier line "Full build ... not yet confirmed" is superseded.)

## Board BRAM sizing, v2 firmware controls, Vivado 32 KB build, and QSPI flash (Arty A7-100T)
- Catch before rebuild: `firmware/robot/powerpc.lds` places `__stack_top` at `0x5080` (20,608 B), which wraps modulo `16384` into `.text` (`0x1080`) under default `memory_size=16384`. Fixed by building `arty_a7-100-nodram` with `--memory_size=32768` (8 x `RAMB36E1`).
- `firmware/robot/Makefile`: added `robot_board.hex` target (`BOARD_CPPFLAGS = -DPIN_BASE=24 -DTPUS=100 -DLOOP_TICKS=6000000 -DSTARTUP_MS=3000 -DPWM_PERIOD_TICKS=100000`).
- `firmware/robot/robot.c`: added `median3` filter, `NO_ECHO_RESET_PASSES=3`, `SLOW_CM=50` / `SW1` 50% 1 kHz software PWM (`wait_with_pwm`), `ST_REV` backup (`d <= 18 cm`, `REV_PASSES=3`), `CLEAR_CM=55`, `MAX_TURN_PASSES=40` timeout + direction flip, `SW0` safety kill (`SAFE (SW0)`), and `LD1`-`LD3` RGB status (`LED_MASK=0x1FF`).
- GHDL verification (`robot_tb`, `robot.bin` 6,488 B):
  - `DISTANCE=0` (`300us`): `TRIG` pulses only, motors `00000000`.
  - `DISTANCE=15` (`300us`): 4 stop passes -> `GPIO_OUT=000000E8` (`REVERSE`) at `@220645ns`, `SPEED L/R` negative.
  - `DISTANCE=31 / 60` (`300us`): `GPIO_OUT=000000D4`, `SPEED L/R` ramps to `1000`.
  - `RANDOM_OBS=1` (`2ms`, `SCALE=100`, `GAIN=100`, `TURN_GAIN=10`): `2000` `POSE` lines, `OBS` `slot=0` `(129.90, 3.84)` and `slot=1` `(6.67, 74.87)`; verified `STOP` (506 us) -> `REV` (640 us) -> `TURN` (730 us) -> `CLEAR` (1375 us) -> `OBS 2`.
- Vivado 2025.1 (`arty_a7-100-nodram`, `--memory_size=32768 --ram_init_file=.../robot_board.hex`): `robot_board.bin` 6,776 B (`robot_board.hex` 14,399 B); LUTs `20,207/63,400` (`31.87%`), FFs `12,160/126,800` (`9.59%`), BRAM `44.5/135` (`32.96%`), DSP `36/240` (`15.00%`); `WNS=+0.059 ns`, `WHS=+0.012 ns`, `0` failing endpoints, `microwatt_0.bit` `2.3M`.
- QSPI flash & cold boot: `openFPGALoader -b arty_a7_100t -f --verify microwatt_0.bit` erased/wrote/verified `S25FL128S` (`0x00000000..0x00250000`, `100%`). UART `/dev/ttyUSB1` (`115200 8N1`) observed `ROBOT START (OAR mode v2)` and `d=-1 cm STOP (no echo)`. Live wired HC-SR04/motor chassis test on Pmod JB remains pending.
