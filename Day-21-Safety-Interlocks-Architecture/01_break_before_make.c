/*
 * ============================================================================
 * Problem: Break-Before-Make Relay Interlocking Controller (Non-Blocking FSM)
 * ============================================================================
 */

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <assert.h>

#define DEADTIME_MS 2000U

typedef enum {
    RELAY_ALL_OFF = 0,
    RELAY_MAINS,
    RELAY_GENERATOR
} power_source_t;

typedef struct {
    bool mains_coil;
    bool gen_coil;
    bool mains_aux_fb;   /* True if Mains physical contact is closed */
    bool gen_aux_fb;     /* True if Generator physical contact is closed */
    bool fault_welded;
    power_source_t active_source;
    power_source_t pending_source;
    uint32_t deadtime_ms_left;
} interlock_ctrl_t;

static void interlock_request_switch(interlock_ctrl_t *ctrl, power_source_t target)
{
    if ((NULL == ctrl) || (ctrl->fault_welded)) {
        return;
    }
    if (target == ctrl->active_source) {
        return;
    }

    /* Break-before-make: immediately de-energize all coils and start dead-time */
    ctrl->mains_coil = false;
    ctrl->gen_coil = false;
    ctrl->active_source = RELAY_ALL_OFF;
    ctrl->pending_source = target;
    ctrl->deadtime_ms_left = DEADTIME_MS;
}

static void interlock_step_10ms(interlock_ctrl_t *ctrl, uint32_t dt_ms)
{
    if ((NULL == ctrl) || (ctrl->fault_welded)) {
        return;
    }

    /* Hardware invariant: never allow both coils energized */
    if (ctrl->mains_coil && ctrl->gen_coil) {
        ctrl->mains_coil = false;
        ctrl->gen_coil = false;
        ctrl->fault_welded = true;
        return;
    }

    if (ctrl->deadtime_ms_left > 0U) {
        ctrl->deadtime_ms_left = (ctrl->deadtime_ms_left > dt_ms) ? (ctrl->deadtime_ms_left - dt_ms) : 0U;
        if (ctrl->deadtime_ms_left > 0U) {
            return;
        }
    }

    if (ctrl->pending_source != ctrl->active_source) {
        /* Verify physical auxiliary contacts are open before closing target */
        if (ctrl->mains_aux_fb || ctrl->gen_aux_fb) {
            ctrl->fault_welded = true;
            return;
        }

        switch (ctrl->pending_source) {
        case RELAY_MAINS:
            ctrl->mains_coil = true;
            ctrl->active_source = RELAY_MAINS;
            break;
        case RELAY_GENERATOR:
            ctrl->gen_coil = true;
            ctrl->active_source = RELAY_GENERATOR;
            break;
        case RELAY_ALL_OFF:
        default:
            ctrl->mains_coil = false;
            ctrl->gen_coil = false;
            ctrl->active_source = RELAY_ALL_OFF;
            break;
        }
    }
}

int main(void)
{
    printf("=== Day 21: Break-Before-Make Interlocking Controller ===\n\n");

    interlock_ctrl_t ctrl = { true, false, false, false, false, RELAY_MAINS, RELAY_MAINS, 0U };

    /* 1. Request switch Mains -> Generator */
    interlock_request_switch(&ctrl, RELAY_GENERATOR);
    assert(!ctrl.mains_coil && !ctrl.gen_coil);
    assert(ctrl.deadtime_ms_left == DEADTIME_MS);

    /* 2. Mid-deadtime check: coils stay OFF */
    interlock_step_10ms(&ctrl, 1000U);
    assert(!ctrl.gen_coil);

    /* 3. Dead-time expires with clean aux feedback -> Generator energizes */
    interlock_step_10ms(&ctrl, 1000U);
    assert(ctrl.gen_coil && !ctrl.mains_coil && (ctrl.active_source == RELAY_GENERATOR));
    printf("1. Safe switch Mains -> Generator after %u ms dead-time.\n", DEADTIME_MS);

    /* 4. Request ALL_OFF -> must stay OFF (never energize Mains!) */
    interlock_request_switch(&ctrl, RELAY_ALL_OFF);
    interlock_step_10ms(&ctrl, 2000U);
    assert(!ctrl.mains_coil && !ctrl.gen_coil && (ctrl.active_source == RELAY_ALL_OFF));
    printf("2. RELAY_ALL_OFF verified safe (both coils OFF).\n");

    /* 5. Welded contact fault check */
    ctrl.mains_aux_fb = true; /* Welded contact stuck closed */
    interlock_request_switch(&ctrl, RELAY_GENERATOR);
    interlock_step_10ms(&ctrl, 2000U);
    assert(ctrl.fault_welded && !ctrl.gen_coil);
    printf("3. Welded auxiliary contact fault detected & blocked.\n");

    return 0;
}
