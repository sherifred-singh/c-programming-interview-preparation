/*
 * ============================================================================
 * Problem: Priority-Based RTOS Task Scheduler & State Lifecycle Simulator
 * ============================================================================
 */

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <assert.h>

#define MAX_TASKS 4U

typedef enum {
    TASK_READY = 0,
    TASK_RUNNING,
    TASK_BLOCKED,
    TASK_SUSPENDED
} task_state_t;

typedef struct {
    const char *name;
    uint8_t priority;       /* Higher number = higher priority */
    uint32_t delay_ticks;   /* Remaining ticks while BLOCKED */
    task_state_t state;
} tcb_t;

static const char *state_to_str(task_state_t state)
{
    switch (state) {
    case TASK_READY:     return "READY";
    case TASK_RUNNING:   return "RUNNING";
    case TASK_BLOCKED:   return "BLOCKED";
    case TASK_SUSPENDED: return "SUSPENDED";
    default:             return "UNKNOWN";
    }
}

/* Decrement delay counters on each 1 ms tick and wake expired BLOCKED tasks */
static void rtos_tick_isr(tcb_t *tasks, size_t count)
{
    if (NULL == tasks) {
        return;
    }

    for (size_t i = 0U; i < count; i++) {
        if ((TASK_BLOCKED == tasks[i].state) && (tasks[i].delay_ticks > 0U)) {
            tasks[i].delay_ticks--;
            if (0U == tasks[i].delay_ticks) {
                tasks[i].state = TASK_READY;
            }
        }
    }
}

/* Select highest-priority READY/RUNNING task; returns index or -1 if none */
static int32_t rtos_schedule_next(tcb_t *tasks, size_t count)
{
    if (NULL == tasks) {
        return -1;
    }

    int32_t best_idx = -1;
    uint8_t best_prio = 0U;

    for (size_t i = 0U; i < count; i++) {
        if (TASK_RUNNING == tasks[i].state) {
            tasks[i].state = TASK_READY;
        }
        if ((TASK_READY == tasks[i].state) && ((best_idx < 0) || (tasks[i].priority > best_prio))) {
            best_prio = tasks[i].priority;
            best_idx = (int32_t)i;
        }
    }

    if (best_idx >= 0) {
        tasks[best_idx].state = TASK_RUNNING;
    }
    return best_idx;
}

static void rtos_task_delay(tcb_t *task, uint32_t ticks)
{
    if ((NULL == task) || (0U == ticks)) {
        return;
    }
    task->delay_ticks = ticks;
    task->state = TASK_BLOCKED;
}

int main(void)
{
    printf("=== Day 18: RTOS TCB Scheduler & State Transitions ===\n\n");

    tcb_t tasks[MAX_TASKS] = {
        { "IdleTask",   0U, 0U, TASK_READY },
        { "LoggerTask", 1U, 0U, TASK_READY },
        { "CanRxTask",  3U, 0U, TASK_READY },
        { "DiagTask",   2U, 0U, TASK_SUSPENDED }
    };

    int32_t running = rtos_schedule_next(tasks, MAX_TASKS);
    assert(running == 2); /* CanRxTask (prio 3) */
    printf("Tick 0: Dispatched -> %s (%s)\n", tasks[running].name, state_to_str(tasks[running].state));

    /* CanRxTask blocks for 2 ticks -> LoggerTask (prio 1) runs */
    rtos_task_delay(&tasks[running], 2U);
    running = rtos_schedule_next(tasks, MAX_TASKS);
    assert(running == 1); /* LoggerTask (prio 1) */
    printf("Tick 0 (CanRx blocked): Dispatched -> %s\n", tasks[running].name);

    /* Advance 2 ticks -> CanRxTask wakes and preempts LoggerTask */
    rtos_tick_isr(tasks, MAX_TASKS);
    rtos_tick_isr(tasks, MAX_TASKS);
    running = rtos_schedule_next(tasks, MAX_TASKS);
    assert(running == 2);
    printf("Tick 2: CanRxTask woke -> Dispatched -> %s\n", tasks[running].name);

    return 0;
}
