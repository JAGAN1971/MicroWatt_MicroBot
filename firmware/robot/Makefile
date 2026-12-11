MW ?= $(HOME)/MicroWatt_MicroBot/microwatt
ARCH = $(shell uname -m)
ifneq ("$(ARCH)", "ppc64")
ifneq ("$(ARCH)", "ppc64le")
	CROSS_COMPILE ?= powerpc64le-linux-gnu-
endif
endif

CC = $(CROSS_COMPILE)gcc
LD = $(CROSS_COMPILE)ld
OBJCOPY = $(CROSS_COMPILE)objcopy

CFLAGS = -fno-asynchronous-unwind-tables -fno-unwind-tables -Os -g -Wall -std=c99 -msoft-float -mno-string -mno-multiple -mno-vsx -mno-altivec -mlittle-endian -fno-stack-protector -mstrict-align -ffreestanding -fdata-sections -ffunction-sections -I$(MW)/include
ASFLAGS = $(CFLAGS)
LDFLAGS = -T powerpc.lds

all: robot.hex

console.o: $(MW)/lib/console.c
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

robot.elf: robot.o head.o console.o
	$(LD) $(LDFLAGS) -o $@ $^

robot.bin: robot.elf
	$(OBJCOPY) -O binary $^ $@

robot.hex: robot.bin
	$(MW)/scripts/bin2hex.py $^ > robot.hex.tmp
	mv -f robot.hex.tmp robot.hex

BOARD_CPPFLAGS = -DPIN_BASE=24 -DTPUS=100 -DLOOP_TICKS=6000000 -DSTARTUP_MS=3000 -DPWM_PERIOD_TICKS=100000

robot_board.o: robot.c
	$(CC) $(BOARD_CPPFLAGS) $(CFLAGS) -c $< -o $@

console_board.o: $(MW)/lib/console.c
	$(CC) $(BOARD_CPPFLAGS) $(CFLAGS) -c $< -o $@

robot_board.elf: robot_board.o head.o console_board.o
	$(LD) $(LDFLAGS) -o $@ $^

robot_board.bin: robot_board.elf
	$(OBJCOPY) -O binary $^ $@

robot_board.hex: robot_board.bin
	$(MW)/scripts/bin2hex.py $^ > $@.tmp
	mv -f $@.tmp $@

clean:
	@rm -f *.o robot.elf robot.bin robot.hex robot_board.elf robot_board.bin robot_board.hex
distclean: clean
	rm -f *~

