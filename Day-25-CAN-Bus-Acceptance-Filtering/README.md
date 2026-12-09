# Day 25: CAN 2.0B Controller & Automotive Telemetry

Standard 11-bit vs Extended 29-bit CAN IDs, 32-bit hardware acceptance mask filtering, and bus-off recovery states.

---

## 📋 Program Index & Summary

| # | Program File | Primary Focus | Time Complexity | Space Complexity | Embedded Key Insight |
| :-: | :--- | :--- | :---: | :---: | :--- |
| **01** | **`01_can_filter_mask.c`** | Hardware CAN Acceptance Filter & Mask Logic Simulator | O(1) | O(1) | Hardware acceptance filtering ensures only relevant CAN packets wake up or interrupt the MCU, saving significant CPU load on high-traffic buses. |

---

## 💡 Embedded Notes & Key Hardware Takeaways

### 1. Hardware CAN Acceptance Filter & Mask Logic Simulator
- **Key Silicon Insight:** Hardware acceptance filtering ensures only relevant CAN packets wake up or interrupt the MCU, saving significant CPU load on high-traffic buses.
- **Technical Design Question:** *What is the difference between Filter ID and Filter Mask?*
- **Engineering Rationale:** The Mask defines which bit positions must be checked ('1' = must match, '0' = don't care). The ID defines the required bit values for those checked positions.

---

## 🛠 How to Compile & Run

```bash
# Compile all programs in this module with strict C99 warnings
gcc -Wall -Wextra -std=c99 -pedantic 01_can_filter_mask.c -o 01_can_filter_mask && ./01_can_filter_mask
```
