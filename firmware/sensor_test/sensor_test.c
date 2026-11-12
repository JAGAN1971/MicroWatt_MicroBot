#include <stdint.h>
#include <stdbool.h>

#include "console.h"
#include "io.h"
#include "microwatt_soc.h"

#define TRIG 0x01
#define ECHO 0x02
#define TICKS_PER_US 100
#define TIMEOUT_TICKS (50000ull * TICKS_PER_US)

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

static void wait_ticks(uint64_t n)
{
        uint64_t s = mftb();
        while (mftb() - s < n)
                ;
}

int main(void)
{
        console_init();
        puts("\nSENSOR TEST START\n");

        writel(TRIG, GPIO_BASE + GPIO_REG_DIR);

        writel(TRIG, GPIO_BASE + GPIO_REG_DATA_SET);
        wait_ticks(15 * TICKS_PER_US);
        writel(TRIG, GPIO_BASE + GPIO_REG_DATA_CLR);

        uint64_t t0 = mftb();
        while (!(readl(GPIO_BASE + GPIO_REG_DATA_IN) & ECHO)) {
                if (mftb() - t0 > TIMEOUT_TICKS) {
                        puts("TIMEOUT waiting for echo\n");
                        return 1;
                }
        }
        uint64_t rise = mftb();
        while (readl(GPIO_BASE + GPIO_REG_DATA_IN) & ECHO) {
                if (mftb() - rise > TIMEOUT_TICKS) {
                        puts("TIMEOUT echo stuck high\n");
                        return 1;
                }
        }
        uint64_t width = mftb() - rise;

        show("echo ticks = ", width);
        show("distance cm = ", width / (58 * TICKS_PER_US));

        puts("SENSOR TEST DONE\n");
        return 0;
}
