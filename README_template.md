# Expense tracker (C++)

<!-- Replace the comments with your own text. Delete this line when done. -->

A menu-driven terminal program that records daily expenses and shows totals by category.

## Build

With CMake 3.16+:

```
cmake -S . -B build
cmake --build build
```

Without CMake (any C++17 compiler):

```
g++ -std=c++17 -Wall -Wextra -o expenses src/main.cpp src/expense.cpp
```

## Run

```
./build/expenses                                  # Visual Studio: build\Debug\expenses.exe
./build/expenses < inputs/normal-session.txt      # a full session without typing
```

## What it does
<!-- The menu, the fields and their rules (date, category, amount, note), what each screen shows. -->

## Design decisions
<!-- Why amounts are paise in a long long. Why input is read line by line. How functions are split. -->

## Tests
<!-- Paste the last line of ./build/selfcheck ("27 passed, 0 failed") and your manual test table (test-cases.md). -->

## Screenshots
<!-- 1. a normal session with the totals  2. wrong inputs being refused  3. the self-check output -->

## Known limits
<!-- e.g. expenses are not saved when the program closes. -->
