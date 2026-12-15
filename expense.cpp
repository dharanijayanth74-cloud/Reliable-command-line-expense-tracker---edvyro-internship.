#include "expense.h"

#include <cctype>
#include <cstddef>

const std::vector<std::string>& categories() {
    static const std::vector<std::string> list = {"Food", "Travel", "Rent", "Bills", "Books", "Health", "Other"};
    return list;
}

std::string trim(const std::string& text) {
    const std::string spaces = " \t\r\n";
    const auto first = text.find_first_not_of(spaces);
    if (first == std::string::npos) {
        return "";
    }
    const auto last = text.find_last_not_of(spaces);
    return text.substr(first, last - first + 1);
}

namespace {
std::string lower(std::string text) {
    for (char& c : text) {
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    return text;
}
}  // namespace

bool parseAmount(const std::string& text, long long& paise) {
    const std::string t = trim(text);
    // Walk the characters ourselves: digits, then optionally '.' and one or two digits, nothing else.
    // (std::stod would accept "1e3", "inf" and "12abc", and gives a double.)
    long long rupees = 0;
    std::size_t i = 0;
    while (i < t.size() && std::isdigit(static_cast<unsigned char>(t[i]))) {
        rupees = rupees * 10 + (t[i] - '0');
        if (rupees > 1000000) {  // also stops a 20-digit number from overflowing
            return false;
        }
        ++i;
    }
    if (i == 0) {  // empty, letters, minus sign, ".5" ...
        return false;
    }
    long long fraction = 0;
    if (i < t.size()) {
        if (t[i] != '.') {
            return false;  // "1,000", "1e3", "12abc"
        }
        ++i;
        const std::size_t decimals = t.size() - i;
        if (decimals < 1 || decimals > 2) {  // "12." or "12.345"
            return false;
        }
        for (; i < t.size(); ++i) {
            if (!std::isdigit(static_cast<unsigned char>(t[i]))) {
                return false;
            }
            fraction = fraction * 10 + (t[i] - '0');
        }
        if (decimals == 1) {
            fraction *= 10;  // "250.5" means 50 paise
        }
    }
    const long long total = rupees * 100 + fraction;
    if (total == 0 || total > 100000000) {  // zero, or above 10,00,000.00 rupees
        return false;
    }
    paise = total;
    return true;
}

bool isValidDate(const std::string& text) {
    if (text.size() != 10) {
        return false;
    }
    for (std::size_t i = 0; i < text.size(); ++i) {
        const bool dash = (i == 4 || i == 7);
        if (dash ? text[i] != '-' : !std::isdigit(static_cast<unsigned char>(text[i]))) {
            return false;
        }
    }
    const int year = std::stoi(text.substr(0, 4));  // safe: only digits, 4 characters
    const int month = std::stoi(text.substr(5, 2));
    const int day = std::stoi(text.substr(8, 2));
    if (year < 2000 || year > 2099 || month < 1 || month > 12 || day < 1) {
        return false;
    }
    static const int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    const bool leap = (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
    const int last = (month == 2 && leap) ? 29 : daysInMonth[month - 1];
    return day <= last;
}

std::string normaliseCategory(const std::string& text) {
    const std::string wanted = lower(trim(text));
    for (const std::string& name : categories()) {
        if (lower(name) == wanted) {
            return name;
        }
    }
    return "";
}

long long categoryTotal(const std::vector<Expense>& expenses, const std::string& category) {
    long long sum = 0;
    for (const Expense& e : expenses) {
        if (e.category == category) {
            sum += e.paise;
        }
    }
    return sum;
}

long long overallTotal(const std::vector<Expense>& expenses) {
    long long sum = 0;
    for (const Expense& e : expenses) {
        sum += e.paise;
    }
    return sum;
}

std::string formatRupees(long long paise) {
    const long long rupees = paise / 100;
    const long long rest = paise % 100;
    const std::string digits = std::to_string(rupees);

    // Indian grouping: the last three digits, then groups of two (1,23,45,678).
    std::string grouped;
    if (digits.size() <= 3) {
        grouped = digits;
    } else {
        const std::string head = digits.substr(0, digits.size() - 3);
        for (std::size_t i = 0; i < head.size(); ++i) {
            if (i > 0 && (head.size() - i) % 2 == 0) {
                grouped += ',';
            }
            grouped += head[i];
        }
        grouped += ',' + digits.substr(digits.size() - 3);
    }
    return "Rs " + grouped + "." + (rest < 10 ? "0" : "") + std::to_string(rest);
}
