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

CFLAGS = -Os -g -Wall -std=c99 -msoft-float -mno-string -mno-multiple -mno-vsx -mno-altivec -mlittle-endian -fno-stack-protector -mstrict-align -ffreestanding -fdata-sections -ffunction-sections -I$(MW)/include
ASFLAGS = $(CFLAGS)
LDFLAGS = -T powerpc.lds

all: motor_s100.hex

console.o: $(MW)/lib/console.c
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

motor_s100.elf: motor_s100.o head.o console.o
	$(LD) $(LDFLAGS) -o $@ $^

motor_s100.bin: motor_s100.elf
	$(OBJCOPY) -O binary $^ $@

motor_s100.hex: motor_s100.bin
	$(MW)/scripts/bin2hex.py $^ > motor_s100.hex.tmp
	mv -f motor_s100.hex.tmp motor_s100.hex

clean:
	@rm -f *.o motor_s100.elf motor_s100.bin motor_s100.hex
distclean: clean
	rm -f *~

