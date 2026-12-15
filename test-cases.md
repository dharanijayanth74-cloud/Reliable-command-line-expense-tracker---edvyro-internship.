# Manual test cases

Run each one, write Pass or Fail, and keep the table in your README.

| # | Screen | You type | Expected | Pass/Fail |
|---|---|---|---|---|
| 1 | Menu | `1` ... valid values | `Saved: ...` line with the amount as Rs x.xx | |
| 2 | Add | date `2026-02-29` | refused: 2026 is not a leap year | |
| 3 | Add | date `2024-02-29` | accepted | |
| 4 | Add | date `03-12-2026` | refused, example shown | |
| 5 | Add | category `TRAVEL` | saved as Travel | |
| 6 | Add | category `Snacks` | refused, list of categories shown | |
| 7 | Add | amount `abc`, then `-20`, then `0` | each refused with a reason | |
| 8 | Add | amount `12.345` | refused (3 decimals) | |
| 9 | Add | amount `1,000` | refused (comma) | |
| 10 | Add | amount `1000000` | accepted: Rs 10,00,000.00 | |
| 11 | Add | amount `1000000.01` | refused (above the maximum) | |
| 12 | Add | empty note | accepted | |
| 13 | Add | 61-character note | refused | |
| 14 | List | (no expenses yet) | `No expenses yet.` | |
| 15 | Category total | `rent` with no rent expenses | `Rent: Rs 0.00 (0 expenses)` | |
| 16 | Overall total | (no expenses yet) | `Total: Rs 0.00 across 0 expenses` | |
| 17 | Menu | `9`, empty line, `two` | `Please type a number from 1 to 5.` each time | |
| 18 | Any prompt | Ctrl+Z then Enter (Windows) / Ctrl+D | program ends with `Bye.`, no endless loop | |
| 19 | Whole program | `inputs/normal-session.txt` | totals as in inputs/README.md | |
| 20 | Build | `-Wall -Wextra` | zero warnings | |
