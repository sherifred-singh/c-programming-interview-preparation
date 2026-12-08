/*
 * ============================================================================
 * Problem: DMA Ping-Pong Double Buffering Controller
 * ============================================================================
 */

#include <stdio.h>
#include <stdint.h>

#define BUF_SIZE 8U

typedef struct {
    uint16_t buffer_a[BUF_SIZE];
    uint16_t buffer_b[BUF_SIZE];
    volatile uint8_t active_dma_buf; /* 0: Filling A, 1: Filling B */
} ping_pong_t;

static void process_buffer(const uint16_t *buf, const char *name)
{
    printf(" -> CPU Processing %s: Sum = ", name);
    uint32_t sum = 0;
    for (size_t i = 0; i < BUF_SIZE; i++) sum += buf[i];
    printf("%u\n", sum);
}

int main(void)
{
    printf("=== Day 24: Ping-Pong DMA Buffer Engine ===\n\n");
    ping_pong_t pp = {.active_dma_buf = 0};

    /* Fill buffer A */
    for (size_t i = 0; i < BUF_SIZE; i++) pp.buffer_a[i] = 100;
    printf("DMA finished filling Buffer A -> Triggering Half-Transfer ISR...\n");
    process_buffer(pp.buffer_a, "Buffer A");

    /* Fill buffer B */
    for (size_t i = 0; i < BUF_SIZE; i++) pp.buffer_b[i] = 200;
    printf("\nDMA finished filling Buffer B -> Triggering Transfer-Complete ISR...\n");
    process_buffer(pp.buffer_b, "Buffer B");

    return 0;
}
