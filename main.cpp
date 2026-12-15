// Expense tracker: the menu loop and the four screens. The rules live in expense.cpp.
#include <algorithm>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

#include "expense.h"

namespace {

// Reads one line and trims it. Returns false at the end of input (Ctrl+D on Linux/macOS, Ctrl+Z then Enter on
// Windows, or the end of a file piped in), so every screen can stop cleanly instead of looping forever.
bool readLine(const std::string& prompt, std::string& line) {
    std::cout << prompt << std::flush;
    if (!std::getline(std::cin, line)) {
        return false;
    }
    line = trim(line);
    return true;
}

const std::size_t kMaxNote = 60;

// "Food/Travel/Rent/..." for prompts and error messages.
std::string categoryChoices() {
    std::string out;
    for (const std::string& name : categories()) {
        out += (out.empty() ? "" : "/") + name;
    }
    return out;
}

// "1 expense", "2 expenses".
std::string countLabel(std::size_t n) {
    return std::to_string(n) + (n == 1 ? " expense" : " expenses");
}

// Asks until the date is valid. Returns false at the end of input.
bool askDate(std::string& date) {
    while (true) {
        if (!readLine("Date (YYYY-MM-DD): ", date)) {
            return false;
        }
        if (isValidDate(date)) {
            return true;
        }
        // Give a specific reason for the classic trap: 29 February in a year that is not a leap year.
        if (date.size() == 10 && date.substr(4) == "-02-29" && date.substr(0, 4) >= "2000" &&
            date.substr(0, 4) <= "2099" && isValidDate(date.substr(0, 4) + "-02-28")) {
            std::cout << "  " << date.substr(0, 4) << " is not a leap year, so it has no 29 February.\n";
        } else {
            std::cout << "  Not a real date. Write it like 2026-12-03 (years 2000-2099).\n";
        }
    }
}

// Asks until the category is one of the known ones. `category` gets the name as listed.
bool askCategory(std::string& category) {
    const std::string prompt = "Category (" + categoryChoices() + "): ";
    while (true) {
        std::string line;
        if (!readLine(prompt, line)) {
            return false;
        }
        category = normaliseCategory(line);
        if (!category.empty()) {
            return true;
        }
        std::cout << "  Unknown category. Choose one of: " << categoryChoices() << "\n";
    }
}

bool askAmount(long long& paise) {
    while (true) {
        std::string line;
        if (!readLine("Amount in rupees (e.g. 250 or 99.50): ", line)) {
            return false;
        }
        if (parseAmount(line, paise)) {
            return true;
        }
        std::cout << "  Write the amount like 250 or 99.50: more than 0, at most 10,00,000, up to 2 decimals.\n";
    }
}

bool askNote(std::string& note) {
    while (true) {
        if (!readLine("Note (optional, up to 60 characters): ", note)) {
            return false;
        }
        if (note.size() <= kMaxNote) {
            return true;  // empty is fine
        }
        std::cout << "  The note has " << note.size() << " characters; the limit is " << kMaxNote << ".\n";
    }
}

void addExpense(std::vector<Expense>& expenses) {
    Expense e;
    // Nothing is stored until all four answers are valid, so an input that ends midway saves nothing.
    if (!askDate(e.date) || !askCategory(e.category) || !askAmount(e.paise) || !askNote(e.note)) {
        return;
    }
    expenses.push_back(e);
    std::cout << "Saved: " << e.date << " " << e.category << " " << formatRupees(e.paise) << "\n";
}

void listExpenses(const std::vector<Expense>& expenses) {
    if (expenses.empty()) {
        std::cout << "No expenses yet.\n";
        return;
    }
    std::cout << std::left << std::setw(4) << "#" << std::setw(12) << "Date" << std::setw(9) << "Category"
              << std::right << std::setw(16) << "Amount" << "  Note\n";
    for (std::size_t i = 0; i < expenses.size(); ++i) {
        const Expense& e = expenses[i];
        std::cout << std::left << std::setw(4) << (i + 1) << std::setw(12) << e.date << std::setw(9) << e.category
                  << std::right << std::setw(16) << formatRupees(e.paise) << "  " << e.note << "\n";
    }
}

void showCategoryTotal(const std::vector<Expense>& expenses) {
    std::string category;
    if (!askCategory(category)) {
        return;
    }
    const std::size_t count = static_cast<std::size_t>(
        std::count_if(expenses.begin(), expenses.end(), [&](const Expense& e) { return e.category == category; }));
    std::cout << category << ": " << formatRupees(categoryTotal(expenses, category)) << " (" << countLabel(count)
              << ")\n";
}

void showOverallTotal(const std::vector<Expense>& expenses) {
    std::cout << "Total: " << formatRupees(overallTotal(expenses)) << " across " << countLabel(expenses.size()) << "\n";

    // Every category with spending, largest first (stable sort keeps menu order for ties).
    std::vector<std::pair<std::string, long long>> rows;
    for (const std::string& name : categories()) {
        const long long sum = categoryTotal(expenses, name);
        if (sum > 0) {
            rows.emplace_back(name, sum);
        }
    }
    std::stable_sort(rows.begin(), rows.end(),
                     [](const auto& a, const auto& b) { return a.second > b.second; });
    for (const auto& row : rows) {
        std::cout << "  " << std::left << std::setw(10) << row.first << std::right << std::setw(14)
                  << formatRupees(row.second) << "\n";
    }
}

}  // namespace

int main() {
    std::vector<Expense> expenses;
    std::cout << "Expense tracker. Amounts are in rupees.\n";
    while (true) {
        std::cout << "\n1) Add expense  2) List  3) Category total  4) Overall total  5) Quit\n";
        std::string choice;
        if (!readLine("Choose 1-5: ", choice) || choice == "5") {
            break;
        }
        if (choice == "1") {
            addExpense(expenses);
        } else if (choice == "2") {
            listExpenses(expenses);
        } else if (choice == "3") {
            showCategoryTotal(expenses);
        } else if (choice == "4") {
            showOverallTotal(expenses);
        } else {
            std::cout << "Please type a number from 1 to 5.\n";
        }
    }
    std::cout << "\nBye.\n";
    return 0;
}
