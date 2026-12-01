/*
 * ============================================================================
 * Problem: FreeRTOS Task State Transitions Simulator
 * ============================================================================
 */

#include <stdio.h>

typedef enum { TASK_RUNNING, TASK_READY, TASK_BLOCKED, TASK_SUSPENDED } task_state_t;

int main(void)
{
    printf("=== Day 18: FreeRTOS Task State Lifecycle ===\n\n");
    task_state_t state = TASK_READY;
    printf("Task Created -> State: READY\n");

    state = TASK_RUNNING;
    printf("Scheduler Dispatches -> State: RUNNING\n");

    state = TASK_BLOCKED;
    printf("Task calls vTaskDelay(100) -> State: BLOCKED (0%% CPU used)\n");

    state = TASK_READY;
    printf("Delay Expired -> State: READY (Awaiting CPU allocation)\n");

    return 0;
}
