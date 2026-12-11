/*
 * ============================================================================
 * Problem: Embedded Low-Power Mode Manager & Wakeup Source Controller
 * ============================================================================
 */

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <assert.h>

#define WAKE_SRC_UART  (1U << 0U)
#define WAKE_SRC_EXTI  (1U << 1U)
#define WAKE_SRC_RTC   (1U << 2U)
#define WAKE_SRC_WKUP  (1U << 3U) /* Dedicated WKUP pin for STANDBY */

typedef enum {
    MODE_RUN = 0,
    MODE_SLEEP,
    MODE_STOP,
    MODE_STANDBY
} power_mode_t;

typedef struct {
    power_mode_t mode;
    uint32_t sram_magic;
    uint32_t wakeup_mask;
    uint32_t wake_count;
} pwr_mgr_t;

static void pwr_init(pwr_mgr_t *pm)
{
    if (NULL == pm) {
        return;
    }
    pm->mode = MODE_RUN;
    pm->sram_magic = 0xA5A55A5AU;
    pm->wakeup_mask = WAKE_SRC_UART | WAKE_SRC_EXTI | WAKE_SRC_RTC | WAKE_SRC_WKUP;
    pm->wake_count = 0U;
}

/* Select deepest valid low-power mode based on idle duration (ms) */
static power_mode_t pwr_enter_idle(pwr_mgr_t *pm, uint32_t idle_ms)
{
    if (NULL == pm) {
        return MODE_RUN;
    }

    if (idle_ms >= 60000U) {
        pm->mode = MODE_STANDBY;
        pm->wakeup_mask = WAKE_SRC_RTC | WAKE_SRC_WKUP; /* Only RTC/WKUP wake STANDBY */
        pm->sram_magic = 0U; /* SRAM lost in STANDBY */
    } else if (idle_ms >= 1000U) {
        pm->mode = MODE_STOP;
        pm->wakeup_mask = WAKE_SRC_EXTI | WAKE_SRC_RTC | WAKE_SRC_WKUP;
    } else if (idle_ms >= 10U) {
        pm->mode = MODE_SLEEP;
        pm->wakeup_mask = WAKE_SRC_UART | WAKE_SRC_EXTI | WAKE_SRC_RTC | WAKE_SRC_WKUP;
    } else {
        pm->mode = MODE_RUN;
    }
    return pm->mode;
}

/* Returns true if event wakes MCU back to MODE_RUN */
static bool pwr_handle_wakeup(pwr_mgr_t *pm, uint32_t wake_src)
{
    if ((NULL == pm) || (MODE_RUN == pm->mode)) {
        return false;
    }

    if (0U != (pm->wakeup_mask & wake_src)) {
        pm->mode = MODE_RUN;
        pm->wake_count++;
        return true;
    }
    return false;
}

int main(void)
{
    printf("=== Day 26: Low-Power Mode Manager & Wakeup FSM ===\n\n");

    pwr_mgr_t pm;
    pwr_init(&pm);

    /* 1. Short idle (50 ms) -> SLEEP; UART wakes it, SRAM intact */
    assert(pwr_enter_idle(&pm, 50U) == MODE_SLEEP);
    assert(pwr_handle_wakeup(&pm, WAKE_SRC_UART));
    assert(pm.sram_magic == 0xA5A55A5AU);
    printf("1. SLEEP (50ms) woke on UART with SRAM preserved.\n");

    /* 2. Medium idle (5000 ms) -> STOP; UART cannot wake, EXTI wakes it */
    assert(pwr_enter_idle(&pm, 5000U) == MODE_STOP);
    assert(!pwr_handle_wakeup(&pm, WAKE_SRC_UART));
    assert(pwr_handle_wakeup(&pm, WAKE_SRC_EXTI));
    assert(pm.sram_magic == 0xA5A55A5AU);
    printf("2. STOP (5s) ignored UART, woke on EXTI with SRAM preserved.\n");

    /* 3. Deep idle (120000 ms) -> STANDBY; SRAM lost, RTC wakes (cold reset) */
    assert(pwr_enter_idle(&pm, 120000U) == MODE_STANDBY);
    assert(pm.sram_magic == 0U);
    assert(!pwr_handle_wakeup(&pm, WAKE_SRC_EXTI));
    assert(pwr_handle_wakeup(&pm, WAKE_SRC_RTC));
    printf("3. STANDBY (120s) lost SRAM as expected, woke via RTC.\n");

    return 0;
}
