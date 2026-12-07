/*
 * ============================================================================
 * Problem: Table-Driven Finite State Machine (Bounds & Invalid-Transition Safe)
 * ============================================================================
 */

#include <stdio.h>
#include <assert.h>

typedef enum {
    STATE_INVALID = 0, /* Sentinel 0 prevents silent transition to STATE_IDLE */
    STATE_IDLE,
    STATE_RUNNING,
    STATE_FAULT,
    STATE_COUNT
} state_t;

typedef enum {
    EVENT_START = 0,
    EVENT_STOP,
    EVENT_FAULT_TRIP,
    EVENT_RESET,
    EVENT_COUNT
} event_t;

static const state_t transition_table[STATE_COUNT][EVENT_COUNT] = {
    [STATE_IDLE]    = { [EVENT_START] = STATE_RUNNING, [EVENT_FAULT_TRIP] = STATE_FAULT },
    [STATE_RUNNING] = { [EVENT_STOP]  = STATE_IDLE,    [EVENT_FAULT_TRIP] = STATE_FAULT },
    [STATE_FAULT]   = { [EVENT_RESET] = STATE_IDLE }
};

static state_t dispatch_event(state_t current, event_t evt)
{
    if ((current <= STATE_INVALID) || (current >= STATE_COUNT) ||
        (evt < 0) || (evt >= EVENT_COUNT)) {
        return STATE_FAULT; /* Out-of-bounds fail-safe */
    }

    state_t next = transition_table[current][evt];
    return (STATE_INVALID == next) ? current : next; /* Ignore invalid events safely */
}

int main(void)
{
    printf("=== Day 15: Table-Driven FSM Dispatch ===\n\n");

    state_t s = STATE_IDLE;

    s = dispatch_event(s, EVENT_START);
    assert(s == STATE_RUNNING);
    printf("1. IDLE + START -> RUNNING\n");

    /* Invalid event in RUNNING must stay in RUNNING (not silently jump to IDLE!) */
    s = dispatch_event(s, EVENT_RESET);
    assert(s == STATE_RUNNING);
    printf("2. RUNNING + RESET (ignored safely) -> RUNNING\n");

    s = dispatch_event(s, EVENT_FAULT_TRIP);
    assert(s == STATE_FAULT);
    printf("3. RUNNING + FAULT_TRIP -> FAULT\n");

    s = dispatch_event(s, EVENT_RESET);
    assert(s == STATE_IDLE);
    printf("4. FAULT + RESET -> IDLE\n");

    return 0;
}
