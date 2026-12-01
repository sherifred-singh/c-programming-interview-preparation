# Day 17: String & Packet Parsing without Heap

Zero-copy reentrant packet tokenization in pure ISO C99 for telemetry commands like 'R2,AUTO,1,120'.

---

## 📋 Program Index & Summary

| # | Program File | Primary Focus | Time Complexity | Space Complexity | Embedded Key Insight |
| :-: | :--- | :--- | :---: | :---: | :--- |
| **01** | **`01_packet_parser.c`** | In-Place Reentrant Telemetry Parser | O(N) linear scan | O(1) zero heap | Standard strtok() uses a global static pointer, making it unsafe for multi-threaded or interrupt environments. Always use a reentrant tokenizer with an explicit state pointer! |

---

## 💡 Embedded Notes & Key Hardware Takeaways

### 1. In-Place Reentrant Telemetry Parser
- **Key Silicon Insight:** Standard strtok() uses a global static pointer, making it unsafe for multi-threaded or interrupt environments. Always use a reentrant tokenizer with an explicit state pointer!
- **Technical Design Question:** *Why does a reentrant zero-copy tokenizer modify the source string?*
- **Engineering Rationale:** It inserts null-terminators ('\0') in place of delimiters to allow zero-copy string references without allocating new memory.

---

## 🛠 How to Compile & Run

```bash
# Compile all programs in this module with strict C99 warnings
gcc -Wall -Wextra -std=c99 -pedantic 01_packet_parser.c -o 01_packet_parser && ./01_packet_parser
```
