# Day 26: Low-Power Modes & Power Management

Sleep, Stop, and Standby mode state machines, peripheral clock gating, and RTC alarm wake-up events.

---

## 📋 Program Index & Summary

| # | Program File | Primary Focus | Time Complexity | Space Complexity | Embedded Key Insight |
| :-: | :--- | :--- | :---: | :---: | :--- |
| **01** | **`01_low_power_manager.c`** | Low-Power Architecture (Sleep vs Stop vs Standby) | O(1) | O(1) | In Stop mode, high-speed clocks are gated, but SRAM and registers are preserved. Standby mode shuts off SRAM (equivalent to cold boot on wake). |

---

## 💡 Embedded Notes & Key Hardware Takeaways

### 1. Low-Power Architecture (Sleep vs Stop vs Standby)
- **Key Silicon Insight:** In Stop mode, high-speed clocks are gated, but SRAM and registers are preserved. Standby mode shuts off SRAM (equivalent to cold boot on wake).
- **Technical Design Question:** *Why must unassigned GPIO pins never be left floating in battery-operated devices?*
- **Engineering Rationale:** Floating CMOS input pins drift between logic 0 and 1, causing both internal transistors to conduct simultaneously (shoot-through current), wasting microamps.

---

## 🛠 How to Compile & Run

```bash
# Compile all programs in this module with strict C99 warnings
gcc -Wall -Wextra -std=c99 -pedantic 01_low_power_manager.c -o 01_low_power_manager && ./01_low_power_manager
```
