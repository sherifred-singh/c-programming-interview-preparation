# Day 22: Bootloader Fundamentals & Vector Relocation

Dual-slot Flash partition layouts, vector table offset register (SCB->VTOR), and safe application jump routines.

---

## 📋 Program Index & Summary

| # | Program File | Primary Focus | Time Complexity | Space Complexity | Embedded Key Insight |
| :-: | :--- | :--- | :---: | :---: | :--- |
| **01** | **`01_bootloader_jump_simulation.c`** | Vector Table Relocation (SCB->VTOR) & Application Jump | O(1) | O(1) | Before jumping to user application from bootloader: disable all interrupts, clear pending flags, relocate VTOR, and load Application MSP. |

---

## 💡 Embedded Notes & Key Hardware Takeaways

### 1. Vector Table Relocation (SCB->VTOR) & Application Jump
- **Key Silicon Insight:** Before jumping to user application from bootloader: disable all interrupts, clear pending flags, relocate VTOR, and load Application MSP.
- **Technical Design Question:** *Why does a bootloader jump crash if interrupts are left enabled?*
- **Engineering Rationale:** An enabled peripheral interrupt will vector through the bootloader's old IVT in low Flash instead of the application's IVT, triggering an unhandled exception.

---

## 🛠 How to Compile & Run

```bash
# Compile all programs in this module with strict C99 warnings
gcc -Wall -Wextra -std=c99 -pedantic 01_bootloader_jump_simulation.c -o 01_bootloader_jump_simulation && ./01_bootloader_jump_simulation
```
