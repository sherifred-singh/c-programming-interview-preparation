/*
 * ============================================================================
 * Problem: Low Power Architecture Modes
 * ============================================================================
 */

#include <stdio.h>

typedef enum { MODE_RUN, MODE_SLEEP, MODE_STOP, MODE_STANDBY } power_mode_t;

int main(void)
{
    printf("=== Day 26: Embedded Low-Power Architecture Comparison ===\n\n");
    printf("1. SLEEP MODE   : CPU core stopped, peripherals running. Fast wake (~1 us).\n");
    printf("2. STOP MODE    : All clocks stopped, SRAM/registers preserved. Wake via EXTI/RTC (~5 us).\n");
    printf("3. STANDBY MODE : Entire core unpowered, SRAM lost. Ultra-low leakage (<1 uA). Wake causes RESET.\n");
    return 0;
}
