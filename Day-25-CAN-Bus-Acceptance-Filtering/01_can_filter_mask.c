/*
 * ============================================================================
 * Problem: CAN Hardware Acceptance Filter & Mask Simulation
 * ============================================================================
 */

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

static bool can_filter_accepts(uint32_t rx_id, uint32_t filter_id, uint32_t mask)
{
    return ((rx_id & mask) == (filter_id & mask));
}

int main(void)
{
    printf("=== Day 25: CAN 2.0B Hardware Acceptance Filter Simulator ===\n\n");

    /* Target: Accept only Engine ECU CAN IDs: 0x7E0 to 0x7E7 (Mask 0x7F8) */
    uint32_t filter_id = 0x7E0;
    uint32_t mask      = 0x7F8;

    uint32_t test_ids[] = {0x7E0, 0x7E2, 0x7E7, 0x7E8, 0x123};

    for (size_t i = 0; i < sizeof(test_ids)/sizeof(test_ids[0]); i++) {
        uint32_t id = test_ids[i];
        bool accept = can_filter_accepts(id, filter_id, mask);
        printf("CAN ID 0x%03X -> %s\n", id, accept ? "ACCEPTED by Silicon Hardware" : "REJECTED (No CPU Interruption)");
    }

    return 0;
}
