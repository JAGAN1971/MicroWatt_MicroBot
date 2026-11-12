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

all: tb_cal.hex

console.o: $(MW)/lib/console.c
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

tb_cal.elf: tb_cal.o head.o console.o
	$(LD) $(LDFLAGS) -o $@ $^

tb_cal.bin: tb_cal.elf
	$(OBJCOPY) -O binary $^ $@

tb_cal.hex: tb_cal.bin
	$(MW)/scripts/bin2hex.py $^ > tb_cal.hex.tmp
	mv -f tb_cal.hex.tmp tb_cal.hex

clean:
	@rm -f *.o tb_cal.elf tb_cal.bin tb_cal.hex
distclean: clean
	rm -f *~

