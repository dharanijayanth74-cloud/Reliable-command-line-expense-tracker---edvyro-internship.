# Input files: test the whole program without typing

Each file is what a user would type, one answer per line. Feed it to the program:

| Shell | Command |
|---|---|
| bash / zsh / Git Bash | `./build/expenses < inputs/normal-session.txt` |
| Windows cmd | `build\expenses.exe < inputs\normal-session.txt` |
| PowerShell | `Get-Content inputs\normal-session.txt \| .\build\expenses.exe` |

(With Visual Studio the program is in `build\Debug\`. Without CMake use the name you gave `g++ -o`.)
The typed answers are not shown on screen when they come from a file; the prompts and replies are.

## normal-session.txt
Adds nine expenses (two categories typed in lower and upper case), lists them, asks for the Food total, shows the
overall total, quits. You should see:
- nine lines starting `Saved:`
- `Food: Rs 1,140.00 (3 expenses)`
- `Total: Rs 6,549.25 across 9 expenses`, then the categories in this order:
  Rent 4,500.00, Food 1,140.00, Books 349.00, Travel 275.00, Bills 199.00, Health 86.25
- `Bye.` at the end

## bad-input-session.txt
Every kind of wrong answer, each followed by a right one. Your program must refuse (with a reason) the dates
`2026-02-30` and `31-12-2026`, the category `Snacks`, the amounts `abc`, `-20`, `12.345`, `1,000` and `0`, and a
71-character note; then save `2026-12-07 Food Rs 99.50`. At the menu, `9`, an empty line and `two` each get
"Please type a number from 1 to 5.". The category `Shopping` is refused, then `Food: Rs 99.50 (1 expense)`
and `Total: Rs 99.50 across 1 expense`.

## eof-midway.txt
The input ends in the middle of adding an expense (as if someone pressed Ctrl+Z / Ctrl+D). The program must stop
quietly with `Bye.` and exit code 0. It must NOT loop forever printing the amount prompt, and must not save a
half-finished expense.
Check the exit code: `echo $?` (bash) or `echo %ERRORLEVEL%` (cmd) right after it ends.
