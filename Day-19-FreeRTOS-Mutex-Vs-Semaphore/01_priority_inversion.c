/*
 * ============================================================================
 * Problem: Mutex with Priority Inheritance (Preventing Priority Inversion)
 * ============================================================================
 */

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <assert.h>

typedef struct {
    const char *name;
    uint8_t base_priority;
    uint8_t active_priority;
    bool blocked;
} task_ctrl_t;

typedef struct {
    task_ctrl_t *owner;
    uint8_t owner_saved_prio;
} pi_mutex_t;

static bool mutex_lock(pi_mutex_t *mtx, task_ctrl_t *caller)
{
    if ((NULL == mtx) || (NULL == caller)) {
        return false;
    }

    if (NULL == mtx->owner) {
        mtx->owner = caller;
        mtx->owner_saved_prio = caller->active_priority;
        return true;
    }

    if (mtx->owner == caller) {
        return true; /* Already owned */
    }

    /* Priority Inheritance: boost owner if caller has higher priority */
    if (caller->active_priority > mtx->owner->active_priority) {
        mtx->owner->active_priority = caller->active_priority;
    }
    caller->blocked = true;
    return false;
}

static bool mutex_unlock(pi_mutex_t *mtx, task_ctrl_t *caller, task_ctrl_t *waiter)
{
    if ((NULL == mtx) || (NULL == caller) || (mtx->owner != caller)) {
        return false; /* Only owner can unlock */
    }

    /* Restore owner's original priority */
    caller->active_priority = mtx->owner_saved_prio;
    mtx->owner = NULL;

    /* Hand off to waiting higher-priority task if any */
    if ((NULL != waiter) && (waiter->blocked)) {
        waiter->blocked = false;
        mtx->owner = waiter;
        mtx->owner_saved_prio = waiter->active_priority;
    }
    return true;
}

int main(void)
{
    printf("=== Day 19: Priority Inversion vs Priority Inheritance ===\n\n");

    task_ctrl_t task_low  = { "Task_L", 1U, 1U, false };
    task_ctrl_t task_med  = { "Task_M", 2U, 2U, false };
    task_ctrl_t task_high = { "Task_H", 3U, 3U, false };
    pi_mutex_t spi_bus_mtx = { NULL, 0U };

    /* 1. Low-priority task locks shared SPI mutex */
    assert(mutex_lock(&spi_bus_mtx, &task_low));
    printf("1. %s locked mutex (prio=%u)\n", task_low.name, task_low.active_priority);

    /* 2. High-priority task tries to lock -> blocks & boosts L to prio 3 */
    assert(!mutex_lock(&spi_bus_mtx, &task_high));
    assert(task_high.blocked);
    assert(task_low.active_priority == task_high.base_priority);
    printf("2. %s blocked; %s boosted to prio=%u (beats %s prio=%u)\n",
           task_high.name, task_low.name, task_low.active_priority,
           task_med.name, task_med.active_priority);

    /* 3. L finishes critical section & unlocks -> L restored, H acquires mutex */
    assert(mutex_unlock(&spi_bus_mtx, &task_low, &task_high));
    assert(task_low.active_priority == task_low.base_priority);
    assert(!task_high.blocked);
    assert(spi_bus_mtx.owner == &task_high);
    printf("3. %s unlocked (restored prio=%u); %s now owns mutex!\n",
           task_low.name, task_low.active_priority, task_high.name);

    return 0;
}
