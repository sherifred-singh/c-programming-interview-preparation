# Day 27: Data Integrity & Checksum Engines

Fast table-driven CRC-32 (IEEE 802.3 Ethernet / Flash bootloader integrity) and XOR checksum frame validators.

---

## 📋 Program Index & Summary

| # | Program File | Primary Focus | Time Complexity | Space Complexity | Embedded Key Insight |
| :-: | :--- | :--- | :---: | :---: | :--- |
| **01** | **`01_crc32_fast.c`** | IEEE 802.3 CRC-32 Calculation for Flash Memory Integrity | O(N) message length | O(1) | Hardware CRC engines in ARM Cortex-M compute 32-bit CRC in 1 CPU cycle per word. Software bitwise CRC is essential for portable fallback. |

---

## 💡 Embedded Notes & Key Hardware Takeaways

### 1. IEEE 802.3 CRC-32 Calculation for Flash Memory Integrity
- **Key Silicon Insight:** Hardware CRC engines in ARM Cortex-M compute 32-bit CRC in 1 CPU cycle per word. Software bitwise CRC is essential for portable fallback.
- **Technical Design Question:** *Why is a simple additive checksum insufficient for firmware images?*
- **Engineering Rationale:** Additive checksums cannot detect byte order swapping (e.g., 0x01, 0x02 has the same sum as 0x02, 0x01) and have blind spots to bit-burst errors.

---

## 🛠 How to Compile & Run

```bash
# Compile all programs in this module with strict C99 warnings
gcc -Wall -Wextra -std=c99 -pedantic 01_crc32_fast.c -o 01_crc32_fast && ./01_crc32_fast
```
