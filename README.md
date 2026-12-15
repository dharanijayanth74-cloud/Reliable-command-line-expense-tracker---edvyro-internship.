# Expense tracker (C++)

A menu-driven terminal program that records daily expenses (date, category, amount, note) and shows totals by category. Amounts are in rupees, shown with Indian digit grouping (e.g. `Rs 10,00,000.00`).

## Build

With CMake 3.16+:

```
cmake -S . -B build
cmake --build build
```

Without CMake (any C++17 compiler):

```
g++ -std=c++17 -Wall -Wextra -o expenses src/main.cpp src/expense.cpp
g++ -std=c++17 -Wall -Wextra -Isrc -o selfcheck tests/selfcheck.cpp src/expense.cpp
```

## Run

```
./build/expenses                                  # Visual Studio: build\Debug\expenses.exe
./build/expenses < inputs/normal-session.txt      # a full session without typing
./build/selfcheck                                 # the 27 automatic checks
```

## What it does

Menu: `1) Add expense  2) List  3) Category total  4) Overall total  5) Quit`

| Field | Rule |
|---|---|
| Date | `YYYY-MM-DD`, a real calendar date, years 2000-2099, 29 Feb only in leap years |
| Category | Food, Travel, Rent, Bills, Books, Health or Other; case and outer spaces ignored (`TRAVEL` is saved as `Travel`) |
| Amount | More than 0, at most 10,00,000, up to 2 decimals; no commas, signs or exponents |
| Note | Optional, up to 60 characters |

Every wrong value is refused with a reason and asked again. Nothing is saved until all four answers are valid. Category total prints e.g. `Food: Rs 1,140.00 (3 expenses)`; overall total prints the count and every category with spending, largest first.

## Design decisions

- **Money is `long long` paise.** `double` cannot store 0.1 exactly, so totals drift. Whole numbers add exactly, and formatting happens only when printing.
- **Input is read line by line** with `std::getline`, then trimmed and checked by our own code. `cin >> number` leaves bad text in the stream and can loop forever; a whole line cannot.
- **End of input means quit.** `readLine` returns `false` at Ctrl+D / Ctrl+Z / end of a piped file; every screen then returns without saving, and the program prints `Bye.` and exits with code 0.
- **Amounts are parsed by hand** (digits, optional `.` and 1-2 digits). `std::stod` would accept `1e3`, `inf` and `12abc`. The rupee value is capped while parsing, so a 20-digit number cannot overflow.
- **Split of responsibilities:** `expense.cpp` holds the rules (parsing, validation, totals, formatting); `main.cpp` only runs the menu and prints screens. `selfcheck.cpp` tests the rules without a test library.
- **Ownership:** all data lives in one `std::vector<Expense>` owned by `main()`; functions borrow it by `const&` (read) or `&` (add). No raw `new`/`delete`.

## Tests

Automatic: `27 passed, 0 failed` (zero warnings with `-Wall -Wextra -Wpedantic`).

Whole-program input files (all verified): `normal-session.txt` gives `Rs 6,549.25 across 9 expenses` and `Food: Rs 1,140.00 (3 expenses)`; `bad-input-session.txt` refuses every bad value and saves only `2026-12-07 Food Rs 99.50`; `eof-midway.txt` ends with `Bye.`, exit code 0, nothing saved.

Manual test table:

| # | Screen | You type | Expected | Result |
|---|---|---|---|---|
| 1 | Menu | `1` ... valid values | `Saved: ...` with `Rs x.xx` | Pass |
| 2 | Add | date `2026-02-29` | refused: 2026 is not a leap year | Pass |
| 3 | Add | date `2024-02-29` | accepted | Pass |
| 4 | Add | date `03-12-2026` | refused, example shown | Pass |
| 5 | Add | category `TRAVEL` | saved as Travel | Pass |
| 6 | Add | category `Snacks` | refused, list of categories shown | Pass |
| 7 | Add | amount `abc`, `-20`, `0` | each refused with a reason | Pass |
| 8 | Add | amount `12.345` | refused (3 decimals) | Pass |
| 9 | Add | amount `1,000` | refused (comma) | Pass |
| 10 | Add | amount `1000000` | accepted: Rs 10,00,000.00 | Pass |
| 11 | Add | amount `1000000.01` | refused (above maximum) | Pass |
| 12 | Add | empty note | accepted | Pass |
| 13 | Add | 61-character note | refused | Pass |
| 14 | List | (no expenses yet) | `No expenses yet.` | Pass |
| 15 | Category total | `rent`, no rent expenses | `Rent: Rs 0.00 (0 expenses)` | Pass |
| 16 | Overall total | (no expenses yet) | `Total: Rs 0.00 across 0 expenses` | Pass |
| 17 | Menu | `9`, empty line, `two` | `Please type a number from 1 to 5.` each time | Pass |
| 18 | Any prompt | Ctrl+D / Ctrl+Z + Enter | ends with `Bye.`, no endless loop | Pass (tested with piped/ended input) |
| 19 | Whole program | `inputs/normal-session.txt` | totals as in inputs/README.md | Pass |
| 20 | Build | `-Wall -Wextra` | zero warnings | Pass |

## Screenshots

Saved in `screenshots/`:

1. `01_normal_session.png` - a normal session with the totals
2. `02_refusals.png` - wrong inputs being refused
3. `03_selfcheck.png` - the self-check output (`27 passed, 0 failed`)

## Known limits

- Expenses are not saved when the program closes.
- Dates are checked for being real calendar dates, but not for being in the past.
