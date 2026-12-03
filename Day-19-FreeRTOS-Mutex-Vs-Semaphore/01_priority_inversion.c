/*
 * ============================================================================
 * Problem: Priority Inversion & Inheritance Explanation
 * ============================================================================
 */

#include <stdio.h>

int main(void)
{
    printf("=== Day 19: Priority Inversion vs Inheritance ===\n\n");
    printf("Priority Inversion Hazard:\n");
    printf(" 1. Low-Priority Task (L) takes Shared Resource Mutex.\n");
    printf(" 2. High-Priority Task (H) preempts L and blocks waiting for Mutex.\n");
    printf(" 3. Medium-Priority Task (M) wakes up and preempts L indefinitely.\n");
    printf(" -> Result: H is starved by M! (Classic Mars Pathfinder bug).\n\n");

    printf("Solution: Priority Inheritance Protocol:\n");
    printf(" When H blocks on Mutex held by L, FreeRTOS temporarily boosts L's priority to match H!\n");
    printf(" This prevents M from preempting L until L releases the Mutex.\n");

    return 0;
}
