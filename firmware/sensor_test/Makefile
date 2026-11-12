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

all: sensor_test.hex

console.o: $(MW)/lib/console.c
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

sensor_test.elf: sensor_test.o head.o console.o
	$(LD) $(LDFLAGS) -o $@ $^

sensor_test.bin: sensor_test.elf
	$(OBJCOPY) -O binary $^ $@

sensor_test.hex: sensor_test.bin
	$(MW)/scripts/bin2hex.py $^ > sensor_test.hex.tmp
	mv -f sensor_test.hex.tmp sensor_test.hex

clean:
	@rm -f *.o sensor_test.elf sensor_test.bin sensor_test.hex
distclean: clean
	rm -f *~

