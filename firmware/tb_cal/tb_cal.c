#include <stdint.h>
#include <stdbool.h>

#include "console.h"
#include "io.h"
#include "microwatt_soc.h"

static inline uint64_t mftb(void)
{
        uint64_t t;
        __asm__ volatile("mftb %0" : "=r" (t));
        return t;
}

static void put_hex(uint64_t v)
{
        for (int i = 60; i >= 0; i -= 4) {
                uint32_t n = (v >> i) & 0xf;
                putchar(n < 10 ? '0' + n : 'a' + n - 10);
        }
}

static void show(const char *name, uint64_t v)
{
        puts(name);
        put_hex(v);
        putchar('\n');
}

int main(void)
{
        console_init();
        puts("\nTB CAL START\n");

        writel(0x01, GPIO_BASE + GPIO_REG_DIR);

        uint64_t a = mftb();
        writel(0x01, GPIO_BASE + GPIO_REG_DATA_SET);
        uint64_t b = mftb();
        for (volatile int i = 0; i < 2000; i++)
                ;
        uint64_t c = mftb();
        writel(0x01, GPIO_BASE + GPIO_REG_DATA_CLR);
        uint64_t d = mftb();

        show("a     = ", a);
        show("b     = ", b);
        show("c     = ", c);
        show("d     = ", d);
        show("c - b = ", c - b);

        puts("TB CAL DONE\n");
        return 0;
}
