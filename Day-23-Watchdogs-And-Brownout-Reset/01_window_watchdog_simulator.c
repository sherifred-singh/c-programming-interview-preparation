/*
 * ============================================================================
 * Problem: Window Watchdog (WWDG) Refresh Window Checker
 * ============================================================================
 */

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

#define WWDG_WINDOW_MIN_MS 20U
#define WWDG_WINDOW_MAX_MS 80U

static bool wwdg_feed(uint32_t elapsed_since_last_feed_ms)
{
    if (elapsed_since_last_feed_ms < WWDG_WINDOW_MIN_MS) {
        printf("RESET: WWDG fed too early (%u ms < %u ms)! Software runaway!\n",
               elapsed_since_last_feed_ms, WWDG_WINDOW_MIN_MS);
        return false;
    }
    if (elapsed_since_last_feed_ms > WWDG_WINDOW_MAX_MS) {
        printf("RESET: WWDG fed too late (%u ms > %u ms)! CPU hung!\n",
               elapsed_since_last_feed_ms, WWDG_WINDOW_MAX_MS);
        return false;
    }
    printf("OK: WWDG fed cleanly within legal window (%u ms).\n", elapsed_since_last_feed_ms);
    return true;
}

int main(void)
{
    printf("=== Day 23: Window Watchdog (WWDG) Simulator ===\n\n");
    wwdg_feed(10); /* Too early */
    wwdg_feed(50); /* Valid */
    wwdg_feed(95); /* Too late */
    return 0;
}
