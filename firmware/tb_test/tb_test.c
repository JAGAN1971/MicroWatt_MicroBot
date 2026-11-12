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
        puts("\nTB TEST START\n");

        uint64_t t0 = mftb();
        for (volatile int i = 0; i < 1000; i++)
                ;
        uint64_t t1 = mftb();
        uint64_t t2 = mftb();

        show("t0      = ", t0);
        show("t1      = ", t1);
        show("t2      = ", t2);
        show("t1 - t0 = ", t1 - t0);

        puts("TB TEST DONE\n");
        return 0;
}
