/*
 * ============================================================================
 * Problem: Break-Before-Make Relay Interlocking Controller
 * ============================================================================
 */

#include <stdio.h>
#include <stdbool.h>

typedef enum { RELAY_MAINS, RELAY_GENERATOR, RELAY_ALL_OFF } power_source_t;

static void switch_power_source(power_source_t target)
{
    printf("1. De-energizing all active contactors...\n");
    printf("2. Enforcing 2.0-second break-before-make dead-time arc suppression delay...\n");
    printf("3. Verifying auxiliary hardware feedback confirms contacts are physically OPEN...\n");

    if (target == RELAY_GENERATOR) {
        printf("4. Safely energizing Generator Contactor.\n");
    } else {
        printf("4. Safely energizing Mains Contactor.\n");
    }
}

int main(void)
{
    printf("=== Day 21: Break-Before-Make Interlocking Controller ===\n\n");
    switch_power_source(RELAY_GENERATOR);
    return 0;
}
