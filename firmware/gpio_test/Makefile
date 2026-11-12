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

all: gpio_test.hex

console.o: $(MW)/lib/console.c
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

gpio_test.elf: gpio_test.o head.o console.o
	$(LD) $(LDFLAGS) -o $@ $^

gpio_test.bin: gpio_test.elf
	$(OBJCOPY) -O binary $^ $@

gpio_test.hex: gpio_test.bin
	$(MW)/scripts/bin2hex.py $^ > gpio_test.hex.tmp
	mv -f gpio_test.hex.tmp gpio_test.hex

clean:
	@rm -f *.o gpio_test.elf gpio_test.bin gpio_test.hex
distclean: clean
	rm -f *~

