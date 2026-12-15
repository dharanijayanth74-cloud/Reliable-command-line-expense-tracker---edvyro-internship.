#pragma once
#include <string>
#include <vector>

// One expense. Money is kept as a whole number of paise (1 rupee = 100 paise) in a long long, so totals are
// exact: with double, 0.1 + 0.2 is 0.30000000000000004 and totals drift.
struct Expense {
    std::string date;      // YYYY-MM-DD
    std::string category;  // exactly as written in categories()
    long long paise = 0;   // more than 0
    std::string note;      // optional, at most 60 characters
};

// The categories the tracker accepts, in menu order. (done)
const std::vector<std::string>& categories();

// Removes spaces and tabs at both ends: "  12.5 " -> "12.5". (done)
std::string trim(const std::string& text);

// "250" -> 25000, "250.5" -> 25050, "0.75" -> 75, " 99.99 " -> 9999.
// Refuses: empty text, letters, a minus sign, zero, more than two decimals, "12." and ".5", commas ("1,000"),
// exponents ("1e3") and anything above 10,00,000.00 rupees. On success sets paise and returns true;
// on failure returns false and leaves paise unchanged.
bool parseAmount(const std::string& text, long long& paise);

// True for a real calendar date written YYYY-MM-DD between 2000-01-01 and 2099-12-31.
// 29 February only in leap years (2024 yes, 2026 no, 2000 yes).
bool isValidDate(const std::string& text);

// "food", "FOOD" and " Food " -> "Food". Unknown or empty text -> "" (an empty string).
std::string normaliseCategory(const std::string& text);

// Sum of paise for one category (a name exactly as in categories()). 0 when there is none.
long long categoryTotal(const std::vector<Expense>& expenses, const std::string& category);

// Sum of paise of every expense. 0 for an empty list.
long long overallTotal(const std::vector<Expense>& expenses);

// Rupees with Indian digit grouping and always two decimals:
// 12345650 -> "Rs 1,23,456.50", 100000 -> "Rs 1,000.00", 5 -> "Rs 0.05", 0 -> "Rs 0.00".
std::string formatRupees(long long paise);
