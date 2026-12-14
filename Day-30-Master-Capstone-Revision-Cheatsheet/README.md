# Day 30: 30-Day Master Capstone & Embedded Cheatsheet

Master consolidation of all 30 days: core C idioms, pointer scaling, bitwise tricks, volatile rules, protocol timings, and interview cheat sheet.

---

## 📋 Program Index & Summary

| # | Program File | Primary Focus | Time Complexity | Space Complexity | Embedded Key Insight |
| :-: | :--- | :--- | :---: | :---: | :--- |
| **01** | **`01_embedded_interview_cheatsheet.c`** | Top 10 Essential Embedded C Interview Code Idioms in One File | O(1) per idiom | O(1) | The ultimate quick-revision compilable reference for technical screening tests and live coding rounds. |

---

## 💡 Embedded Notes & Key Hardware Takeaways

### 1. Top 10 Essential Embedded C Interview Code Idioms in One File
- **Key Silicon Insight:** The ultimate quick-revision compilable reference for technical screening tests and live coding rounds.
- **Technical Design Question:** *What is the single most important rule in embedded firmware design?*
- **Engineering Rationale:** Determinism: Always know the upper bound of execution time and memory usage for every function.

---

## 🛠 How to Compile & Run

```bash
# Compile all programs in this module with strict C99 warnings
gcc -Wall -Wextra -std=c99 -pedantic 01_embedded_interview_cheatsheet.c -o 01_embedded_interview_cheatsheet && ./01_embedded_interview_cheatsheet
```
