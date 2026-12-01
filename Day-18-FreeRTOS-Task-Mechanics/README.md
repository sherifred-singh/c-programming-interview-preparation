# Day 18: FreeRTOS Task Mechanics & TCB

Understanding FreeRTOS Task Control Blocks (TCB), task priorities, preemptive scheduling, and stack watermarking.

---

## 📋 Program Index & Summary

| # | Program File | Primary Focus | Time Complexity | Space Complexity | Embedded Key Insight |
| :-: | :--- | :--- | :---: | :---: | :--- |
| **01** | **`01_task_state_machine.c`** | Task State Architecture (Running, Ready, Blocked, Suspended) | O(1) | O(1) | In FreeRTOS, tasks in the Blocked state consume 0% CPU time while awaiting a timer or event. |

---

## 💡 Embedded Notes & Key Hardware Takeaways

### 1. Task State Architecture (Running, Ready, Blocked, Suspended)
- **Key Silicon Insight:** In FreeRTOS, tasks in the Blocked state consume 0% CPU time while awaiting a timer or event.
- **Technical Design Question:** *How does uxTaskGetStackHighWaterMark() detect stack overflow?*
- **Engineering Rationale:** At creation, FreeRTOS fills task stack memory with a known byte pattern (0xA5). High water mark checks how many 0xA5 bytes remain untouched.

---

## 🛠 How to Compile & Run

```bash
# Compile all programs in this module with strict C99 warnings
gcc -Wall -Wextra -std=c99 -pedantic 01_task_state_machine.c -o 01_task_state_machine && ./01_task_state_machine
```
