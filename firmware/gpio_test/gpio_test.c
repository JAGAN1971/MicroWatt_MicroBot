#include <stdint.h>
#include <stdbool.h>

#include "console.h"
#include "io.h"
#include "microwatt_soc.h"

static void put_hex(uint32_t v)
{
        for (int i = 28; i >= 0; i -= 4) {
                uint32_t n = (v >> i) & 0xf;
                putchar(n < 10 ? '0' + n : 'a' + n - 10);
        }
}

static void show(const char *name, uint32_t v)
{
        puts(name);
        put_hex(v);
        putchar('\n');
}

int main(void)
{
        console_init();
        puts("\nGPIO TEST START\n");

        writel(0xFF, GPIO_BASE + GPIO_REG_DIR);
        show("DIR      = ", readl(GPIO_BASE + GPIO_REG_DIR));

        writel(0xA5, GPIO_BASE + GPIO_REG_DATA_OUT);
        show("DATA_OUT = ", readl(GPIO_BASE + GPIO_REG_DATA_OUT));

        writel(0x0F, GPIO_BASE + GPIO_REG_DATA_CLR);
        show("after CLR 0x0F = ", readl(GPIO_BASE + GPIO_REG_DATA_OUT));

        writel(0x42, GPIO_BASE + GPIO_REG_DATA_SET);
        show("after SET 0x42 = ", readl(GPIO_BASE + GPIO_REG_DATA_OUT));

        show("DATA_IN  = ", readl(GPIO_BASE + GPIO_REG_DATA_IN));

        puts("GPIO TEST DONE\n");
        return 0;
}
