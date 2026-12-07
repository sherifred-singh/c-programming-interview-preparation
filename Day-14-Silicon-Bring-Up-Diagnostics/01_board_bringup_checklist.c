/*
 * ============================================================================
 * Problem: 5-Step Hardware Board Bring-Up Diagnostics (Threshold Validated)
 * ============================================================================
 */

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <assert.h>

#define MIN_COLD_OHMS     10000U
#define MAX_STANDBY_MA    50U
#define EXPECTED_HSE_KHZ  8000U
#define CORTEX_M4_IDCODE  0x2BA01477U

typedef struct {
    bool visual_microscope_pass;
    uint32_t vdd_to_gnd_ohms;
    uint32_t standby_current_ma;
    uint32_t hse_measured_khz;
    uint32_t swd_idcode;
} board_bringup_t;

static bool verify_board_health(const board_bringup_t *check)
{
    if (NULL == check) {
        return false;
    }
    if (!check->visual_microscope_pass) {
        return false;
    }
    if (check->vdd_to_gnd_ohms < MIN_COLD_OHMS) {
        return false; /* Short circuit on VDD rail */
    }
    if (check->standby_current_ma >= MAX_STANDBY_MA) {
        return false; /* Excessive current draw */
    }
    if ((check->hse_measured_khz < (EXPECTED_HSE_KHZ - 10U)) ||
        (check->hse_measured_khz > (EXPECTED_HSE_KHZ + 10U))) {
        return false; /* Crystal out of tolerance */
    }
    if (check->swd_idcode != CORTEX_M4_IDCODE) {
        return false; /* SWD communication failed */
    }
    return true;
}

int main(void)
{
    printf("=== Day 14: 5-Step Silicon Bring-Up Diagnostics ===\n\n");

    board_bringup_t good_board = { true, 45000U, 18U, 8000U, CORTEX_M4_IDCODE };
    assert(verify_board_health(&good_board));
    printf("1. Healthy board passed all 5 threshold checks.\n");

    board_bringup_t shorted_board = good_board;
    shorted_board.vdd_to_gnd_ohms = 12U;
    assert(!verify_board_health(&shorted_board));
    assert(!verify_board_health(NULL));
    printf("2. Shorted VDD rail (12 Ohm) and NULL pointer rejected.\n");

    return 0;
}
