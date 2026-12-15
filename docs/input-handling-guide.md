# Reading input safely in C++

Most crashes and endless loops in menu programs come from input. Five habits fix nearly all of them.

## 1. Read whole lines, then check them
`std::cin >> number` stops at the first character that cannot be part of a number. If someone types `abc`, the
stream goes into a failed state, the `abc` stays in the input, and every later `>>` fails at once: the menu
prints itself forever.

Read one whole line with `std::getline`, trim it, then check it yourself:

```cpp
std::string line;
if (!std::getline(std::cin, line)) {   // false at the end of input
    return;                            // stop cleanly
}
line = trim(line);
```

## 2. Treat "end of input" as "quit"
`std::getline` returns false when there is no more input: Ctrl+D (Linux/macOS), Ctrl+Z then Enter (Windows), or the
end of a file piped in with `<`. Check its result every time. Ignoring it is the classic endless loop.

## 3. Keep money in whole paise
`double` cannot store 0.1 exactly. Add 0.1 ten times and you get 0.9999999999999999. Store `long long` paise
(`250.50` rupees is `25050`), add whole numbers, and only format at the end. Banks and payment systems do the same.

## 4. Know what the conversion functions really do
| Call | Result |
|---|---|
| `std::stoi("42")` | 42 |
| `std::stoi("12abc")` | 12: the rest is silently ignored |
| `std::stoi("abc")` | throws `std::invalid_argument` |
| `std::stoi("99999999999")` | throws `std::out_of_range` |
| `std::stod("1e3")` | 1000 |

If you use them, pass the second argument (`std::size_t used`) and check that the whole text was used, and catch
both exceptions. For amounts this pack asks you to walk the characters yourself: it is short and exact.

## 5. Line up columns with `<iomanip>`
`std::setw(n)` pads only the NEXT value; `std::left` and `std::right` stay until you change them.

```cpp
std::cout << std::left << std::setw(12) << e.date << std::setw(9) << e.category
          << std::right << std::setw(16) << formatRupees(e.paise) << "  " << e.note << "\n";
```

## Compiler warnings are free bug reports
Build with `-Wall -Wextra` (GCC/Clang) or `/W4` (Visual Studio) and fix every warning before you submit. The
starter builds with zero warnings; keep it that way.
