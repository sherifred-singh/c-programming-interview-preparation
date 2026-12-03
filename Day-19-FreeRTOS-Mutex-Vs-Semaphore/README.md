# Day 19: FreeRTOS Synchronization: Mutex vs Semaphore

Deep dive into Priority Inversion, Priority Inheritance protocol, Mutex ownership rules, and Binary Semaphores for task signaling.

---

## 📋 Program Index & Summary

| # | Program File | Primary Focus | Time Complexity | Space Complexity | Embedded Key Insight |
| :-: | :--- | :--- | :---: | :---: | :--- |
| **01** | **`01_priority_inversion.c`** | Priority Inversion and Priority Inheritance Demonstration | O(1) | O(1) | A Mutex has ownership and implements Priority Inheritance. A Binary Semaphore has NO ownership and does NOT prevent priority inversion! |

---

## 💡 Embedded Notes & Key Hardware Takeaways

### 1. Priority Inversion and Priority Inheritance Demonstration
- **Key Silicon Insight:** A Mutex has ownership and implements Priority Inheritance. A Binary Semaphore has NO ownership and does NOT prevent priority inversion!
- **Technical Design Question:** *Can a Mutex be unlocked by an ISR?*
- **Engineering Rationale:** NO! A mutex can only be released by the specific task that acquired it. Semaphores, however, can be signaled from an ISR.

---

## 🛠 How to Compile & Run

```bash
# Compile all programs in this module with strict C99 warnings
gcc -Wall -Wextra -std=c99 -pedantic 01_priority_inversion.c -o 01_priority_inversion && ./01_priority_inversion
```
