/*
 * ============================================================================
 * Problem: FreeRTOS FromISR Queue Push & Priority Wakeup Pattern
 * ============================================================================
 */

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <assert.h>

#define QUEUE_CAP 8U

typedef struct {
    uint8_t buf[QUEUE_CAP];
    size_t head;
    size_t tail;
    size_t count;
    uint8_t waiting_task_prio;
    bool task_waiting;
} isr_queue_t;

static bool xQueueSendFromISR_Sim(isr_queue_t *q, uint8_t byte,
                                  uint8_t running_prio,
                                  bool *pxHigherPriorityTaskWoken)
{
    if ((NULL == q) || (NULL == pxHigherPriorityTaskWoken)) {
        return false;
    }

    if (q->count >= QUEUE_CAP) {
        return false; /* Queue full: non-blocking drop in ISR */
    }

    q->buf[q->tail] = byte;
    q->tail = (q->tail + 1U) % QUEUE_CAP;
    q->count++;

    if ((q->task_waiting) && (q->waiting_task_prio > running_prio)) {
        *pxHigherPriorityTaskWoken = true;
    }
    return true;
}

static bool xQueueReceive_Sim(isr_queue_t *q, uint8_t *out_byte)
{
    if ((NULL == q) || (NULL == out_byte) || (0U == q->count)) {
        return false;
    }

    *out_byte = q->buf[q->head];
    q->head = (q->head + 1U) % QUEUE_CAP;
    q->count--;
    return true;
}

int main(void)
{
    printf("=== Day 20: FreeRTOS FromISR Queue & Deferred Processing ===\n\n");

    isr_queue_t uart_q = { {0}, 0U, 0U, 0U, 3U, true }; /* Worker prio = 3 */
    uint8_t current_running_prio = 1U;
    bool higher_woken = false;

    /* 1. ISR pushes byte while lower-priority task (prio 1) is running */
    assert(xQueueSendFromISR_Sim(&uart_q, 0xA5U, current_running_prio, &higher_woken));
    assert(higher_woken);
    printf("1. Pushed 0xA5 in ISR -> portYIELD_FROM_ISR(%s)\n", higher_woken ? "TRUE" : "FALSE");

    /* 2. Fill remaining queue slots and verify overflow protection */
    for (uint8_t i = 1U; i < QUEUE_CAP; i++) {
        assert(xQueueSendFromISR_Sim(&uart_q, (uint8_t)(0x10U + i), current_running_prio, &higher_woken));
    }
    assert(!xQueueSendFromISR_Sim(&uart_q, 0xFFU, current_running_prio, &higher_woken));
    printf("2. Queue full protection verified (count=%lu)\n", (unsigned long)uart_q.count);

    /* 3. Worker task drains first byte */
    uint8_t rx = 0U;
    assert(xQueueReceive_Sim(&uart_q, &rx) && (rx == 0xA5U));
    printf("3. Worker task popped first byte: 0x%02X\n", rx);

    return 0;
}
