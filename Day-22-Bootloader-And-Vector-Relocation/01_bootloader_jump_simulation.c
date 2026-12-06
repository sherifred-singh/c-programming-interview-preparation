/*
 * ============================================================================
 * Problem: Bootloader to Application Jump Sequence Simulation
 * ============================================================================
 */

#include <stdio.h>
#include <stdint.h>

#define APP_START_ADDRESS 0x08008000U /* Sector 2 Flash */

typedef void (*app_entry_t)(void);

static void simulate_bootloader_jump(uint32_t app_base_addr)
{
    printf("1. Verifying application integrity (CRC check passed)...\n");
    printf("2. Disabling all peripheral interrupts (__disable_irq())...\n");
    printf("3. Relocating Vector Table Offset Register: SCB->VTOR = 0x%08X\n", app_base_addr);
    printf("4. Setting Main Stack Pointer (MSP) to *(uint32_t *)0x%08X\n", app_base_addr);
    printf("5. Fetching Reset Handler address from *(uint32_t *)(0x%08X + 4)\n", app_base_addr);
    printf("6. Branching to application reset handler!\n");
}

int main(void)
{
    printf("=== Day 22: Bootloader Jump & Vector Relocation ===\n\n");
    simulate_bootloader_jump(APP_START_ADDRESS);
    return 0;
}
