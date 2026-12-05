# Day 21: System Architecture & Safety Interlocks

Break-before-make interlocking delays, capacitive power-failure brownout flushes, and hardware fault latches.

---

## 📋 Program Index & Summary

| # | Program File | Primary Focus | Time Complexity | Space Complexity | Embedded Key Insight |
| :-: | :--- | :--- | :---: | :---: | :--- |
| **01** | **`01_break_before_make.c`** | Break-Before-Make Contact Interlocking State Machine | O(1) | O(1) | When switching high-power contactors (e.g. Mains to Generator), an uncommanded overlapping arc causes a dead phase-to-phase short. Enforce a 2.0s dead-time delay! |

---

## 💡 Embedded Notes & Key Hardware Takeaways

### 1. Break-Before-Make Contact Interlocking State Machine
- **Key Silicon Insight:** When switching high-power contactors (e.g. Mains to Generator), an uncommanded overlapping arc causes a dead phase-to-phase short. Enforce a 2.0s dead-time delay!
- **Technical Design Question:** *Why is software interlocking insufficient without hardware interlocking?*
- **Engineering Rationale:** Software can crash or hang if MCU clock stops. Safety-critical systems require electrical hardware interlocks (mechanical auxiliary contacts) backing software logic.

---

## 🛠 How to Compile & Run

```bash
# Compile all programs in this module with strict C99 warnings
gcc -Wall -Wextra -std=c99 -pedantic 01_break_before_make.c -o 01_break_before_make && ./01_break_before_make
```
