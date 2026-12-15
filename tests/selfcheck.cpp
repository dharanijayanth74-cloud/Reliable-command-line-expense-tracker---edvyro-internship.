// 27 quick checks for expense.cpp, without a test library.
//   g++ -std=c++17 -Wall -Wextra -Isrc -o selfcheck tests/selfcheck.cpp src/expense.cpp
//   ./selfcheck          (Windows: selfcheck.exe)
// Some "is refused" checks pass before you start, because the empty functions refuse everything.
// They must still pass when you finish.
#include <iostream>
#include <string>
#include <vector>

#include "expense.h"

namespace {

int passed = 0;
int failed = 0;

void check(const std::string& name, bool ok) {
    (ok ? passed : failed)++;
    std::cout << (ok ? "PASS  " : "FAIL  ") << name << "\n";
}

bool amountIs(const std::string& text, long long wanted) {
    long long paise = -1;
    return parseAmount(text, paise) && paise == wanted;
}

bool refused(const std::string& text) {
    long long paise = -1;
    return !parseAmount(text, paise) && paise == -1;  // refused, and paise left unchanged
}

}  // namespace

int main() {
    check("\"250\" is 25000 paise", amountIs("250", 25000));
    check("\"250.5\" is 25050 paise", amountIs("250.5", 25050));
    check("\"0.75\" is 75 paise", amountIs("0.75", 75));
    check("spaces around \" 99.99 \" are ignored", amountIs(" 99.99 ", 9999));
    check("the maximum, 1000000 rupees, is accepted", amountIs("1000000", 100000000));
    check("empty, letters, minus and zero are refused",
          refused("") && refused("abc") && refused("-5") && refused("0") && refused("0.00"));
    check("three decimals, 1e3, \"12.\", \".5\" and \"1,000\" are refused",
          refused("12.345") && refused("1e3") && refused("12.") && refused(".5") && refused("1,000"));
    check("above the maximum and a 20-digit number are refused",
          refused("1000000.01") && refused("99999999999999999999"));

    check("2026-12-03 is a date", isValidDate("2026-12-03"));
    check("29 February is fine in 2024 and 2000", isValidDate("2024-02-29") && isValidDate("2000-02-29"));
    check("29 February 2026 is refused", !isValidDate("2026-02-29"));
    check("month 13, month 00 and 31 April are refused",
          !isValidDate("2026-13-01") && !isValidDate("2026-00-10") && !isValidDate("2026-04-31"));
    check("wrong shapes are refused",
          !isValidDate("2026-4-5") && !isValidDate("03-12-2026") && !isValidDate("2026/12/03") && !isValidDate(""));
    check("years outside 2000-2099 are refused", !isValidDate("1999-12-31") && !isValidDate("2100-01-01"));

    check("\"food\" becomes Food", normaliseCategory("food") == "Food");
    check("\" TRAVEL \" becomes Travel", normaliseCategory(" TRAVEL ") == "Travel");
    check("unknown and empty categories give \"\"", normaliseCategory("Snacks").empty() && normaliseCategory("").empty());

    const std::vector<Expense> sample = {
        {"2026-12-01", "Food", 12050, "Breakfast with team"},
        {"2026-12-02", "Travel", 4500, "Bus pass top-up"},
        {"2026-12-03", "Food", 25000, "Lunch"},
        {"2026-12-06", "Food", 76950, "Groceries"},
    };
    check("Food total is 114000 paise", categoryTotal(sample, "Food") == 114000);
    check("a category with no spending totals 0", categoryTotal(sample, "Rent") == 0);
    check("overall total adds everything", overallTotal(sample) == 118500);
    check("totals of an empty list are 0", overallTotal({}) == 0 && categoryTotal({}, "Food") == 0);

    check("formatRupees(0) is \"Rs 0.00\"", formatRupees(0) == "Rs 0.00");
    check("formatRupees(5) is \"Rs 0.05\"", formatRupees(5) == "Rs 0.05");
    check("formatRupees(99999) is \"Rs 999.99\"", formatRupees(99999) == "Rs 999.99");
    check("formatRupees(100000) is \"Rs 1,000.00\"", formatRupees(100000) == "Rs 1,000.00");
    check("formatRupees(12345650) is \"Rs 1,23,456.50\"", formatRupees(12345650) == "Rs 1,23,456.50");
    check("formatRupees(100000000) is \"Rs 10,00,000.00\"", formatRupees(100000000) == "Rs 10,00,000.00");

    std::cout << "\n" << passed << " passed, " << failed << " failed\n";
    return failed == 0 ? 0 : 1;
}
