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
#ifndef PWM_PERIOD_TICKS
#define PWM_PERIOD_TICKS 0
#endif

#define TRIG       (0x01u << PIN_BASE)
#define ECHO       (0x02u << PIN_BASE)
#define L_IN1      (1u << (PIN_BASE + 2))
#define L_IN2      (1u << (PIN_BASE + 3))
#define R_IN1      (1u << (PIN_BASE + 4))
#define R_IN2      (1u << (PIN_BASE + 5))
#define L_EN       (1u << (PIN_BASE + 6))
#define R_EN       (1u << (PIN_BASE + 7))
#define EN_BOTH    (L_EN | R_EN)
#define MOTOR_MASK (0xFCu << PIN_BASE)

#define FWD_DIR    (L_IN1 | R_IN1)
#define REV_DIR    (L_IN2 | R_IN2)
#define TURN_R_DIR (L_IN1 | R_IN2)
#define TURN_L_DIR (L_IN2 | R_IN1)

/* On-board Arty A7-100T I/O (safe when PIN_BASE >= 24) */
#define SW0_BIT (1u << 14)
#define SW1_BIT (1u << 15)
#define LED_B1  (1u << 0)
#define LED_G1  (1u << 1)
#define LED_R1  (1u << 2)
#define LED_B2  (1u << 3)
#define LED_G2  (1u << 4)
#define LED_R2  (1u << 5)
#define LED_B3  (1u << 6)
#define LED_G3  (1u << 7)
#define LED_R3  (1u << 8)
#define LED_MASK 0x1FFu

#define OBSTACLE_CM          30
#define BACKUP_CM            18
#define SLOW_CM              50
#define CLEAR_CM             55
#define STOP_PASSES          4
#define REV_PASSES           3
#define MAX_TURN_PASSES      40
#define NO_ECHO_RESET_PASSES 3

#define FWD_DUTY_PCT   100
#define SLOW_DUTY_PCT  50
#define TURN_DUTY_PCT  75
#define REV_DUTY_PCT   60

enum { ST_FWD, ST_STOP, ST_REV, ST_TURN };

static uint32_t g_led_bits = 0;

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

static void set_leds(uint32_t bits)
{
        if (PIN_BASE >= 24)
                g_led_bits = bits & LED_MASK;
        else
                g_led_bits = 0;
}

static void drive_gpio(uint32_t motor_bits)
{
        writel((motor_bits & MOTOR_MASK) | g_led_bits, GPIO_BASE + GPIO_REG_DATA_OUT);
}

static void wait_with_pwm(uint32_t dir_bits, uint32_t en_bits, int duty_pct, uint64_t total_ticks)
{
        if (en_bits == 0 || duty_pct <= 0) {
                drive_gpio(0);
                wait_ticks(total_ticks);
                return;
        }
        if (PWM_PERIOD_TICKS == 0 || duty_pct >= 100) {
                drive_gpio(dir_bits | en_bits);
                wait_ticks(total_ticks);
                return;
        }

        uint64_t start = mftb();
        uint64_t period = (uint64_t)PWM_PERIOD_TICKS;
        uint64_t on_ticks = (period * (uint64_t)duty_pct) / 100u;

        while (1) {
                uint64_t elapsed = mftb() - start;
                if (elapsed >= total_ticks)
                        break;
                uint64_t rem = total_ticks - elapsed;
                uint64_t hi = on_ticks < rem ? on_ticks : rem;
                drive_gpio(dir_bits | en_bits);
                wait_ticks(hi);

                elapsed = mftb() - start;
                if (elapsed >= total_ticks)
                        break;
                rem = total_ticks - elapsed;
                uint64_t off_ticks = period - on_ticks;
                uint64_t lo = off_ticks < rem ? off_ticks : rem;
                if (lo > 0) {
                        drive_gpio(dir_bits);
                        wait_ticks(lo);
                }
        }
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

static int median3(int a, int b, int c)
{
        if (a > b) { int t = a; a = b; b = t; }
        if (b > c) { int t = b; b = c; c = t; }
        if (a > b) { int t = a; a = b; b = t; }
        return b;
}

static uint32_t read_switches(void)
{
        if (PIN_BASE < 24)
                return 0;
        return readl(GPIO_BASE + GPIO_REG_DATA_IN);
}

static void log_action(int d, const char *act, const char **last)
{
        if (act != *last) {
                puts("d=");
                put_num(d);
                puts(" cm ");
                puts(act);
                puts("\n");
                *last = act;
        }
}

int main(void)
{
        console_init();
        puts("\nROBOT START (OAR mode v2)\n");

        uint32_t dir_mask = 0xFDu << PIN_BASE;
        if (PIN_BASE >= 24)
                dir_mask |= LED_MASK;
        writel(dir_mask, GPIO_BASE + GPIO_REG_DIR);

        set_leds(LED_R1);
        drive_gpio(0);
        wait_ticks((uint64_t)STARTUP_MS * 1000 * TPUS);

        int state = ST_FWD;
        int stop_count = 0;
        int rev_count = 0;
        int turn_count = 0;
        int no_echo_count = 0;
        bool turn_left = false;
        int hist[3] = { 0, 0, 0 };
        bool hist_valid = false;
        const char *last = 0;

        for (;;) {
                int raw = measure_cm();
                uint32_t sw = read_switches();

                if (sw & SW0_BIT) {
                        set_leds(LED_R1 | LED_R3);
                        drive_gpio(0);
                        log_action(raw, "SAFE (SW0)", &last);
                        wait_ticks(LOOP_TICKS);
                        continue;
                }

                if (raw < 0) {
                        no_echo_count++;
                        set_leds(LED_R1 | LED_R3);
                        drive_gpio(0);
                        log_action(raw, "STOP (no echo)", &last);
                        if (no_echo_count >= NO_ECHO_RESET_PASSES) {
                                state = ST_STOP;
                                stop_count = 0;
                                turn_count = 0;
                                hist_valid = false;
                        }
                        wait_ticks(LOOP_TICKS);
                        continue;
                }

                no_echo_count = 0;
                if (!hist_valid) {
                        hist[0] = hist[1] = hist[2] = raw;
                        hist_valid = true;
                } else {
                        hist[0] = hist[1];
                        hist[1] = hist[2];
                        hist[2] = raw;
                }
                int d = median3(hist[0], hist[1], hist[2]);

                const char *act;
                uint32_t m_dir = 0;
                uint32_t m_en = 0;
                int duty = 0;

                if (state == ST_FWD) {
                        if (d <= OBSTACLE_CM) {
                                state = ST_STOP;
                                stop_count = 0;
                                act = "STOP";
                                set_leds(LED_R1);
                        } else if (d <= SLOW_CM || (sw & SW1_BIT)) {
                                act = "SLOW";
                                m_dir = FWD_DIR;
                                m_en = EN_BOTH;
                                duty = SLOW_DUTY_PCT;
                                set_leds(LED_G1 | LED_R1 | LED_G2);
                        } else {
                                act = "FORWARD";
                                m_dir = FWD_DIR;
                                m_en = EN_BOTH;
                                duty = FWD_DUTY_PCT;
                                set_leds(LED_G1 | LED_G2);
                        }
                } else if (state == ST_STOP) {
                        act = "STOP";
                        set_leds(LED_R1);
                        if (++stop_count >= STOP_PASSES) {
                                if (d <= BACKUP_CM) {
                                        state = ST_REV;
                                        rev_count = 0;
                                } else {
                                        state = ST_TURN;
                                        turn_count = 0;
                                }
                        }
                } else if (state == ST_REV) {
                        act = "REVERSE";
                        m_dir = REV_DIR;
                        m_en = EN_BOTH;
                        duty = REV_DUTY_PCT;
                        set_leds(LED_R1 | LED_R2);
                        if (++rev_count >= REV_PASSES) {
                                state = ST_TURN;
                                turn_count = 0;
                        }
                } else {
                        if (d > CLEAR_CM) {
                                state = ST_FWD;
                                act = "FORWARD";
                                m_dir = FWD_DIR;
                                m_en = EN_BOTH;
                                duty = (sw & SW1_BIT) ? SLOW_DUTY_PCT : FWD_DUTY_PCT;
                                set_leds(LED_G1 | LED_G2);
                        } else if (turn_count >= MAX_TURN_PASSES) {
                                turn_left = !turn_left;
                                state = ST_STOP;
                                stop_count = 0;
                                turn_count = 0;
                                act = "STOP (turn timeout)";
                                set_leds(LED_R1 | LED_B3);
                        } else {
                                act = turn_left ? "TURN LEFT" : "TURN RIGHT";
                                m_dir = turn_left ? TURN_L_DIR : TURN_R_DIR;
                                m_en = EN_BOTH;
                                duty = TURN_DUTY_PCT;
                                set_leds(LED_B1 | LED_B2);
                                turn_count++;
                        }
                }

                log_action(d, act, &last);
                wait_with_pwm(m_dir, m_en, duty, LOOP_TICKS);
        }
}
