# Day 29: Live Coding Simulation: Telemetry Packet Engine

Full 30-minute end-to-end coding test: frame builder, CRC calculation, and RS-485 byte stream serialization.

---

## 📋 Program Index & Summary

| # | Program File | Primary Focus | Time Complexity | Space Complexity | Embedded Key Insight |
| :-: | :--- | :--- | :---: | :---: | :--- |
| **01** | **`01_telemetry_engine.c`** | Full Telemetry Frame Encoder & Decoder Simulation | O(N) frame length | O(1) static buffer | Senior technical interview coding rounds test full-stack ability: structuring a protocol header, calculating CRC, handling corrupt frames, and decoding safely. |

---

## 💡 Embedded Notes & Key Hardware Takeaways

### 1. Full Telemetry Frame Encoder & Decoder Simulation
- **Key Silicon Insight:** Senior technical interview coding rounds test full-stack ability: structuring a protocol header, calculating CRC, handling corrupt frames, and decoding safely.
- **Technical Design Question:** *How do you detect a truncated frame in serial communication?*
- **Engineering Rationale:** By using a 3.5 character inter-frame timeout (Modbus RTU style) or an explicit length byte verified against received byte count before CRC checking.

---

## 🛠 How to Compile & Run

```bash
# Compile all programs in this module with strict C99 warnings
gcc -Wall -Wextra -std=c99 -pedantic 01_telemetry_engine.c -o 01_telemetry_engine && ./01_telemetry_engine
```
