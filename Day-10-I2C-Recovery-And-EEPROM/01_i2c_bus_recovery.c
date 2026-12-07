/*
 * ============================================================================
 * Problem: I2C Bus Stuck-Low Recovery via 9 SCL Clock Pulses (With Timeout)
 * ============================================================================
 */

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <assert.h>

static uint8_t g_pulses_until_free = 0U;
static uint8_t g_scl_pulse_count = 0U;

static void SCL_Set(bool high) { (void)high; }
static void SDA_Set(bool high) { (void)high; }

static bool SDA_Read(void)
{
    return (g_scl_pulse_count >= g_pulses_until_free);
}

/* Returns true if SDA freed and STOP issued; false if slave stayed stuck */
static bool i2c_bus_clear_recovery(void)
{
    g_scl_pulse_count = 0U;
    SDA_Set(true);

    if (SDA_Read()) {
        return true; /* Bus already free */
    }

    for (uint8_t i = 0U; i < 9U; i++) {
        SCL_Set(false);
        SCL_Set(true);
        g_scl_pulse_count++;

        if (SDA_Read()) {
            /* Generate STOP: SDA low -> SCL high -> SDA high */
            SDA_Set(false);
            SCL_Set(true);
            SDA_Set(true);
            return true;
        }
    }

    return false; /* Permanent hardware fault (needs slave power-cycle) */
}

int main(void)
{
    printf("=== Day 10: I2C 9-Clock Bus Recovery Routine ===\n\n");

    /* Case 1: Slave stuck for 5 clocks -> recovers on pulse 5 */
    g_pulses_until_free = 5U;
    assert(i2c_bus_clear_recovery() && (g_scl_pulse_count == 5U));
    printf("1. Recovered stuck SDA after %u SCL pulses.\n", g_scl_pulse_count);

    /* Case 2: Slave shorted / stuck > 9 clocks -> returns false */
    g_pulses_until_free = 20U;
    assert(!i2c_bus_clear_recovery() && (g_scl_pulse_count == 9U));
    printf("2. Permanent SDA stuck-low detected after 9 pulses (returns false).\n");

    return 0;
}
