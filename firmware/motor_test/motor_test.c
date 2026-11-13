#include <stdint.h>
#include <stdbool.h>

#include "console.h"
#include "io.h"
#include "microwatt_soc.h"

#define L_IN1 (1 << 2)
#define L_IN2 (1 << 3)
#define R_IN1 (1 << 4)
#define R_IN2 (1 << 5)
#define L_EN  (1 << 6)
#define R_EN  (1 << 7)
#define MOTOR_MASK 0xFC
#define TICKS_PER_US 100

static inline uint64_t mftb(void)
{
        uint64_t t;
        __asm__ volatile("mftb %0" : "=r" (t));
        return t;
}

static void wait_us(uint64_t us)
{
        uint64_t s = mftb();
        while (mftb() - s < us * TICKS_PER_US)
                ;
}

static void set_pins(uint32_t v)
{
        writel(v, GPIO_BASE + GPIO_REG_DATA_OUT);
}

int main(void)
{
        console_init();
        puts("\nMOTOR TEST START\n");

        writel(MOTOR_MASK, GPIO_BASE + GPIO_REG_DIR);

        puts("both forward\n");
        set_pins(L_IN1 | R_IN1 | L_EN | R_EN);
        wait_us(1000);

        puts("left reverse\n");
        set_pins(L_IN2 | R_IN1 | L_EN | R_EN);
        wait_us(1000);

        puts("stop\n");
        set_pins(0);
        wait_us(1000);

        puts("MOTOR TEST DONE\n");
        return 0;
}
