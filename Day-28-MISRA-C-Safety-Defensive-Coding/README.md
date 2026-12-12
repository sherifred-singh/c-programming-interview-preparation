# Day 28: Defensive Programming & MISRA-C Safety

Applying mandatory MISRA-C rules: explicit fixed-width types, side-effect avoidance in macros, and preventing arithmetic buffer overflows.

---

## 📋 Program Index & Summary

| # | Program File | Primary Focus | Time Complexity | Space Complexity | Embedded Key Insight |
| :-: | :--- | :--- | :---: | :---: | :--- |
| **01** | **`01_misra_defensive_rules.c`** | MISRA-C Compliance Patterns in Firmware | O(1) | O(1) | MISRA-C Rule 17.2 forbids recursion; Rule 11.4 forbids arbitrary pointer casting without explicit alignment and type safety. |

---

## 💡 Embedded Notes & Key Hardware Takeaways

### 1. MISRA-C Compliance Patterns in Firmware
- **Key Silicon Insight:** MISRA-C Rule 17.2 forbids recursion; Rule 11.4 forbids arbitrary pointer casting without explicit alignment and type safety.
- **Technical Design Question:** *Why does MISRA-C require the 'default' case in all switch statements?*
- **Engineering Rationale:** Even if all enum values are handled, hardware memory corruption or electrical noise could corrupt the state variable. The default case handles illegal states safely.

---

## 🛠 How to Compile & Run

```bash
# Compile all programs in this module with strict C99 warnings
gcc -Wall -Wextra -std=c99 -pedantic 01_misra_defensive_rules.c -o 01_misra_defensive_rules && ./01_misra_defensive_rules
```
