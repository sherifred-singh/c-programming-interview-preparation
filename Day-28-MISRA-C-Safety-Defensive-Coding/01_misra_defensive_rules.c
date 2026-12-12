/*
 * ============================================================================
 * Problem: MISRA-C Defensive Programming Guidelines
 * ============================================================================
 */

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

/* Safe bounded integer addition preventing overflow */
static bool safe_add_uint16(uint16_t a, uint16_t b, uint16_t *result)
{
    if (!result) return false;
    if (a > (UINT16_MAX - b)) {
        return false; /* Overflow detected safely without wrapping! */
    }
    *result = a + b;
    return true;
}

int main(void)
{
    printf("=== Day 28: MISRA-C Defensive Arithmetic Guard ===\n\n");

    uint16_t res = 0;
    if (safe_add_uint16(60000, 10000, &res)) {
        printf("Sum = %u\n", res);
    } else {
        printf("OVERFLOW PREVENTED: 60000 + 10000 exceeds 16-bit capacity (65535)!\n");
    }

    return 0;
}
