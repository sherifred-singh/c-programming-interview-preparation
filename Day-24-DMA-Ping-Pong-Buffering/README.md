# Day 24: Direct Memory Access (DMA) & Double Buffering

Ping-pong double-buffering architecture allowing CPU processing on Buffer A while DMA controller fills Buffer B.

---

## 📋 Program Index & Summary

| # | Program File | Primary Focus | Time Complexity | Space Complexity | Embedded Key Insight |
| :-: | :--- | :--- | :---: | :---: | :--- |
| **01** | **`01_ping_pong_dma.c`** | Ping-Pong Double Buffering Data Engine | O(1) buffer switch | O(2N) dual buffers | Double buffering eliminates data corruption and CPU busy-wait loops during high-speed ADC sampling or audio processing. |

---

## 💡 Embedded Notes & Key Hardware Takeaways

### 1. Ping-Pong Double Buffering Data Engine
- **Key Silicon Insight:** Double buffering eliminates data corruption and CPU busy-wait loops during high-speed ADC sampling or audio processing.
- **Technical Design Question:** *What is the role of Half-Transfer (HT) interrupt in circular DMA?*
- **Engineering Rationale:** In circular DMA, the Half-Transfer interrupt signals the first half of the buffer is ready for CPU processing, while Transfer-Complete signals the second half is ready.

---

## 🛠 How to Compile & Run

```bash
# Compile all programs in this module with strict C99 warnings
gcc -Wall -Wextra -std=c99 -pedantic 01_ping_pong_dma.c -o 01_ping_pong_dma && ./01_ping_pong_dma
```
