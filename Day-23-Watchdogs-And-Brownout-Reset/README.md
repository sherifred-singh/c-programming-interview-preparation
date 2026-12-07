# Day 23: Watchdog Timers & Brown-Out Reset (BOR)

Independent Watchdog (IWDG) vs Window Watchdog (WWDG) and handling supply brown-out voltage events.

---

## 📋 Program Index & Summary

| # | Program File | Primary Focus | Time Complexity | Space Complexity | Embedded Key Insight |
| :-: | :--- | :--- | :---: | :---: | :--- |
| **01** | **`01_window_watchdog_simulator.c`** | Window Watchdog (WWDG) Timing Window Validation | O(1) | O(1) | An independent watchdog only catches deadlocks (too late). A window watchdog catches software running too fast (erratic branch or loop skip). |

---

## 💡 Embedded Notes & Key Hardware Takeaways

### 1. Window Watchdog (WWDG) Timing Window Validation
- **Key Silicon Insight:** An independent watchdog only catches deadlocks (too late). A window watchdog catches software running too fast (erratic branch or loop skip).
- **Technical Design Question:** *Why does kicking a WWDG too early trigger an immediate MCU reset?*
- **Engineering Rationale:** WWDG enforces both an upper and lower time limit. Kicking before the window opens indicates runaway program counter execution.

---

## 🛠 How to Compile & Run

```bash
# Compile all programs in this module with strict C99 warnings
gcc -Wall -Wextra -std=c99 -pedantic 01_window_watchdog_simulator.c -o 01_window_watchdog_simulator && ./01_window_watchdog_simulator
```
