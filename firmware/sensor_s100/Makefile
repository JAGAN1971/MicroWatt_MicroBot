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

all: sensor_s100.hex

console.o: $(MW)/lib/console.c
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

sensor_s100.elf: sensor_s100.o head.o console.o
	$(LD) $(LDFLAGS) -o $@ $^

sensor_s100.bin: sensor_s100.elf
	$(OBJCOPY) -O binary $^ $@

sensor_s100.hex: sensor_s100.bin
	$(MW)/scripts/bin2hex.py $^ > sensor_s100.hex.tmp
	mv -f sensor_s100.hex.tmp sensor_s100.hex

clean:
	@rm -f *.o sensor_s100.elf sensor_s100.bin sensor_s100.hex
distclean: clean
	rm -f *~

