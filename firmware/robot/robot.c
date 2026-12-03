#include <stdint.h>
#include <stdbool.h>

#include "console.h"
#include "io.h"
#include "microwatt_soc.h"

#ifndef PIN_BASE
#define PIN_BASE 0
#endif
#ifndef TPUS
#define TPUS 1
#endif
#ifndef STARTUP_MS
#define STARTUP_MS 0
#endif
#ifndef LOOP_TICKS
#define LOOP_TICKS 2000
#endif
#define TRIG  (0x01u << PIN_BASE)
#define ECHO  (0x02u << PIN_BASE)
#define L_IN1 (1u << (PIN_BASE + 2))
#define L_IN2 (1u << (PIN_BASE + 3))
#define R_IN1 (1u << (PIN_BASE + 4))
#define R_IN2 (1u << (PIN_BASE + 5))
#define L_EN  (1u << (PIN_BASE + 6))
#define R_EN  (1u << (PIN_BASE + 7))
#define FWD     (L_IN1 | R_IN1 | L_EN | R_EN)
#define TURN_R  (L_IN1 | R_IN2 | L_EN | R_EN)

#define OBSTACLE_CM 30
#define CLEAR_CM    45
#define STOP_PASSES 4

enum { ST_FWD, ST_STOP, ST_TURN };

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
        wait_ticks(15 * TPUS);
        writel(TRIG, GPIO_BASE + GPIO_REG_DATA_CLR);

        uint64_t t0 = mftb();
        while (!(readl(GPIO_BASE + GPIO_REG_DATA_IN) & ECHO))
                if (mftb() - t0 > 1000 * TPUS)
                        return -1;
        uint64_t rise = mftb();
        while (readl(GPIO_BASE + GPIO_REG_DATA_IN) & ECHO)
                if (mftb() - rise > 25000 * TPUS)
                        return -1;
        uint64_t width = mftb() - rise;
        return (int)((width + 29 * TPUS) / (58 * TPUS));
}

int main(void)
{
        console_init();
        puts("\nROBOT START (OAR mode)\n");
        writel(0xFDu << PIN_BASE, GPIO_BASE + GPIO_REG_DIR);
        motors(0);
        wait_ticks((uint64_t)STARTUP_MS * 1000 * TPUS);

        int state = ST_FWD;
        int stop_count = 0;
        const char *last = 0;

        for (;;) {
                int d = measure_cm();
                const char *act;

                if (d < 0) {
                        act = "STOP (no echo)";
                        motors(0);
                } else if (state == ST_FWD) {
                        if (d <= OBSTACLE_CM) {
                                state = ST_STOP;
                                stop_count = 0;
                                act = "STOP";
                                motors(0);
                        } else {
                                act = "FORWARD";
                                motors(FWD);
                        }
                } else if (state == ST_STOP) {
                        act = "STOP";
                        motors(0);
                        if (++stop_count >= STOP_PASSES)
                                state = ST_TURN;
                } else {
                        if (d > CLEAR_CM) {
                                state = ST_FWD;
                                act = "FORWARD";
                                motors(FWD);
                        } else {
                                act = "TURN RIGHT";
                                motors(TURN_R);
                        }
                }

                if (act != last) {
                        puts("d=");
                        put_num(d);
                        puts(" cm ");
                        puts(act);
                        puts("\n");
                        last = act;
                }
                wait_ticks(LOOP_TICKS);
        }
}
