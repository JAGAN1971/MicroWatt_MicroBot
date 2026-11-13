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

all: motor_test.hex

console.o: $(MW)/lib/console.c
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

motor_test.elf: motor_test.o head.o console.o
	$(LD) $(LDFLAGS) -o $@ $^

motor_test.bin: motor_test.elf
	$(OBJCOPY) -O binary $^ $@

motor_test.hex: motor_test.bin
	$(MW)/scripts/bin2hex.py $^ > motor_test.hex.tmp
	mv -f motor_test.hex.tmp motor_test.hex

clean:
	@rm -f *.o motor_test.elf motor_test.bin motor_test.hex
distclean: clean
	rm -f *~

