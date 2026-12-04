# Day 20: FreeRTOS Queues & ISR Context Rules

The mandatory '...FromISR' API rule, deferred interrupt processing (bottom halves), and xHigherPriorityTaskWoken context switches.

---

## 📋 Program Index & Summary

| # | Program File | Primary Focus | Time Complexity | Space Complexity | Embedded Key Insight |
| :-: | :--- | :--- | :---: | :---: | :--- |
| **01** | **`01_queue_from_isr_pattern.c`** | xQueueSendFromISR and Deferred Interrupt Processing Pattern | O(1) | O(N) queue storage | Never call blocking FreeRTOS APIs (e.g. xQueueSend) inside an ISR. Always use the non-blocking FromISR variant with portYIELD_FROM_ISR(). |

---

## 💡 Embedded Notes & Key Hardware Takeaways

### 1. xQueueSendFromISR and Deferred Interrupt Processing Pattern
- **Key Silicon Insight:** Never call blocking FreeRTOS APIs (e.g. xQueueSend) inside an ISR. Always use the non-blocking FromISR variant with portYIELD_FROM_ISR().
- **Technical Design Question:** *What does xHigherPriorityTaskWoken do?*
- **Engineering Rationale:** If sending to the queue unblocks a task with a higher priority than the currently running task, it triggers an immediate context switch at the end of the ISR.

---

## 🛠 How to Compile & Run

```bash
# Compile all programs in this module with strict C99 warnings
gcc -Wall -Wextra -std=c99 -pedantic 01_queue_from_isr_pattern.c -o 01_queue_from_isr_pattern && ./01_queue_from_isr_pattern
```
