/*
 * ============================================================================
 * Day 30 Master Capstone: Top 10 Embedded C Interview Idioms
 * ============================================================================
 */

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

#define SET_BIT(reg, bit)    ((reg) |= (1U << (bit)))
#define CLEAR_BIT(reg, bit)  ((reg) &= ~(1U << (bit)))
#define TOGGLE_BIT(reg, bit) ((reg) ^= (1U << (bit)))
#define CHECK_BIT(reg, bit)  (((reg) >> (bit)) & 1U)
#define IS_POW2(n)           (((n) > 0U) && (((n) & ((n) - 1U)) == 0U))

int main(void)
{
    printf("==============================================================\n");
    printf("   🏆 30-DAY EMBEDDED C INTERVIEW PREPARATION CAPSTONE       \n");
    printf("   Author: Sherifred Singh | Embedded Firmware Engineer       \n");
    printf("==============================================================\n\n");

    uint32_t reg = 0;
    SET_BIT(reg, 3);
    printf("1. Bit 3 set in register: 0x%02X\n", reg);
    printf("2. Is 128 Power of 2?     %s\n", IS_POW2(128) ? "YES" : "NO");
    printf("3. Pointer arithmetic scaling: ptr + 1 advances by sizeof(*ptr)\n");
    printf("4. Volatile prevents register caching in multi-threaded/ISR flows\n");
    printf("5. Table-driven FSM guarantees constant O(1) transition speed\n");
    printf("\nCONGRATULATIONS: 30-Day Embedded C Interview Suite Complete!\n");

    return 0;
}
