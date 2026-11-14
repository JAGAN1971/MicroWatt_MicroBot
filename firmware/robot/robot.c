#include <stdint.h>
#include <stdbool.h>

#include "console.h"
#include "io.h"
#include "microwatt_soc.h"

#define TRIG  0x01
#define ECHO  0x02
#define L_IN1 (1 << 2)
#define L_IN2 (1 << 3)
#define R_IN1 (1 << 4)
#define R_IN2 (1 << 5)
#define L_EN  (1 << 6)
#define R_EN  (1 << 7)
#define FWD   (L_IN1 | R_IN1 | L_EN | R_EN)
#define SPIN  (L_IN2 | R_IN1 | L_EN | R_EN)

static inline uint64_t mftb(void)
{
        uint64_t t;
        __asm__ volatile("mftb %0" : "=r" (t));
        return t;
}

static void wait_ticks(uint64_t n)
{
        uint64_t s = mftb();
        while (mftb() - s < n)
                ;
}

static void put_num(int v)
{
        char b[12];
        int n = 0;
        if (v < 0) {
                putchar('-');
                v = -v;
        }
        if (v == 0)
                putchar('0');
        while (v > 0) {
                b[n++] = '0' + v % 10;
                v /= 10;
        }
        while (n > 0)
                putchar(b[--n]);
}

static void motors(uint32_t v)
{
        writel(v, GPIO_BASE + GPIO_REG_DATA_OUT);
}

static int measure_cm(void)
{
        writel(TRIG, GPIO_BASE + GPIO_REG_DATA_SET);
        wait_ticks(15);
        writel(TRIG, GPIO_BASE + GPIO_REG_DATA_CLR);

        uint64_t t0 = mftb();
        while (!(readl(GPIO_BASE + GPIO_REG_DATA_IN) & ECHO))
                if (mftb() - t0 > 1000)
                        return -1;
        uint64_t rise = mftb();
        while (readl(GPIO_BASE + GPIO_REG_DATA_IN) & ECHO)
                if (mftb() - rise > 25000)
                        return -1;
        uint64_t width = mftb() - rise;
        return (int)((width + 29) / 58);
}

int main(void)
{
        console_init();
        puts("\nROBOT START\n");
        writel(0xFD, GPIO_BASE + GPIO_REG_DIR);

        const char *last = 0;
        for (int i = 0; i < 400; i++) {
                int d = measure_cm();
                const char *act;
                if (d < 0) {
                        act = "STOP (invalid)";
                        motors(0);
                } else if (d > 30) {
                        act = "FORWARD";
                        motors(FWD);
                } else if (d > 15) {
                        act = (i & 1) ? "SLOW on" : "SLOW off";
                        motors((i & 1) ? FWD : 0);
                } else {
                        act = "TURN";
                        motors(SPIN);
                }
                if (act != last) {
                puts("d=");
                put_num(d);
                puts(" ");
                puts(act);
                puts("\n");
                last = act;
                }
                wait_ticks(2000);
        }
        motors(0);
        puts("ROBOT DONE\n");
        return 0;
}
