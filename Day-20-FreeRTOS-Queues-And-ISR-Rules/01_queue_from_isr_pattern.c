/*
 * ============================================================================
 * Problem: FreeRTOS FromISR Pattern & Deferred Processing
 * ============================================================================
 */

#include <stdio.h>
#include <stdbool.h>

static void UART_ISR_Simulated(void)
{
    bool xHigherPriorityTaskWoken = false;
    printf("1. UART Byte Arrived in Hardware ISR.\n");
    printf("2. Calling xQueueSendFromISR(&uart_queue, &byte, &xHigherPriorityTaskWoken)...\n");

    xHigherPriorityTaskWoken = true; /* Higher priority worker unblocked */

    if (xHigherPriorityTaskWoken) {
        printf("3. portYIELD_FROM_ISR() invoked -> Immediate Context Switch to Processing Task!\n");
    }
}

int main(void)
{
    printf("=== Day 20: FreeRTOS ISR Context Rules ===\n\n");
    UART_ISR_Simulated();
    return 0;
}
