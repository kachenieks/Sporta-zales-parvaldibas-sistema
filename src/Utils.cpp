#include "Utils.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <sstream>

#ifdef _WIN32
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

namespace Utils {

namespace {

bool isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
}

int daysInMonth(int year, int month) {
    static const int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month == 2 && isLeapYear(year)) {
        return 29;
    }
    return days[month - 1];
}

bool allDigits(const std::string& text) {
    return std::all_of(text.begin(), text.end(),
                       [](unsigned char c) { return std::isdigit(c) != 0; });
}

std::string formatCurrentTime(const char* format) {
    std::time_t now = std::time(nullptr);
    std::tm* local = std::localtime(&now);
    char buffer[32];
    std::strftime(buffer, sizeof(buffer), format, local);
    return buffer;
}

}  // namespace

void setupConsole() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
}

std::string trim(const std::string& text) {
    const char* spaces = " \t\r\n";
    std::size_t first = text.find_first_not_of(spaces);
    if (first == std::string::npos) {
        return "";
    }
    std::size_t last = text.find_last_not_of(spaces);
    return text.substr(first, last - first + 1);
}

std::string toLower(const std::string& text) {
    std::string result = text;
    std::transform(result.begin(), result.end(), result.begin(),
                   [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return result;
}

bool containsIgnoreCase(const std::string& text, const std::string& part) {
    return toLower(text).find(toLower(part)) != std::string::npos;
}

std::vector<std::string> split(const std::string& text, char delimiter) {
    std::vector<std::string> parts;
    // Saglabājam arī tukšus laukus, piemēram, nenorādītu e-pastu vai aiziešanas laiku.
    std::size_t start = 0;
    while (true) {
        std::size_t position = text.find(delimiter, start);
        if (position == std::string::npos) {
            parts.push_back(text.substr(start));
            break;
        }
        parts.push_back(text.substr(start, position - start));
        start = position + 1;
    }
    return parts;
}

std::string joinStrings(const std::vector<std::string>& values, char delimiter) {
    std::string result;
    for (std::size_t i = 0; i < values.size(); ++i) {
        if (i > 0) {
            result += delimiter;
        }
        result += values[i];
    }
    return result;
}

std::string joinInts(const std::vector<int>& values, char delimiter) {
    std::vector<std::string> texts;
    texts.reserve(values.size());
    for (int value : values) {
        texts.push_back(std::to_string(value));
    }
    return joinStrings(texts, delimiter);
}

std::string cleanText(const std::string& value, const std::string& fieldName) {
    std::string clean = trim(value);
    if (clean.empty()) {
        throw std::invalid_argument(fieldName + " nedrīkst būt tukšs.");
    }
    if (clean.find('|') != std::string::npos || clean.find('\n') != std::string::npos) {
        throw std::invalid_argument(fieldName + " satur aizliegtu simbolu.");
    }
    return clean;
}

bool parseInt(const std::string& text, int& result) {
    std::string clean = trim(text);
    if (clean.empty()) {
        return false;
    }
    try {
        std::size_t used = 0;
        int value = std::stoi(clean, &used);
        // Skaitlim jāaizņem viss ievadītais teksts, ne tikai tā sākums.
        if (used != clean.size()) {
            return false;
        }
        result = value;
        return true;
    } catch (const std::exception&) {
        return false;
    }
}

bool parseDouble(const std::string& text, double& result) {
    std::string clean = trim(text);
    std::replace(clean.begin(), clean.end(), ',', '.');
    if (clean.empty()) {
        return false;
    }
    try {
        std::size_t used = 0;
        double value = std::stod(clean, &used);
        if (used != clean.size() || !std::isfinite(value)) {
            return false;
        }
        result = value;
        return true;
    } catch (const std::exception&) {
        return false;
    }
}

int toInt(const std::string& text, const std::string& fieldName) {
    int value = 0;
    if (!parseInt(text, value)) {
        throw std::invalid_argument(fieldName + " nav korekts vesels skaitlis: " + text);
    }
    return value;
}

double toDouble(const std::string& text, const std::string& fieldName) {
    double value = 0.0;
    if (!parseDouble(text, value)) {
        throw std::invalid_argument(fieldName + " nav korekts skaitlis: " + text);
    }
    return value;
}

bool isValidDate(const std::string& date) {
    if (date.size() != 10 || date[4] != '-' || date[7] != '-') {
        return false;
    }
    std::string yearText = date.substr(0, 4);
    std::string monthText = date.substr(5, 2);
    std::string dayText = date.substr(8, 2);
    if (!allDigits(yearText) || !allDigits(monthText) || !allDigits(dayText)) {
        return false;
    }
    int year = std::stoi(yearText);
    int month = std::stoi(monthText);
    int day = std::stoi(dayText);
    if (year < 1900 || year > 2200 || month < 1 || month > 12 || day < 1) {
        return false;
    }
    return day <= daysInMonth(year, month);
}

bool isValidTime(const std::string& time) {
    if (time.size() != 5 || time[2] != ':') {
        return false;
    }
    std::string hourText = time.substr(0, 2);
    std::string minuteText = time.substr(3, 2);
    if (!allDigits(hourText) || !allDigits(minuteText)) {
        return false;
    }
    return std::stoi(hourText) < 24 && std::stoi(minuteText) < 60;
}

bool isValidDateTime(const std::string& dateTime) {
    if (dateTime.size() != 16 || dateTime[10] != ' ') {
        return false;
    }
    return isValidDate(dateTime.substr(0, 10)) && isValidTime(dateTime.substr(11, 5));
}

bool isValidPhone(const std::string& phone) {
    int digits = 0;
    for (char c : phone) {
        if (std::isdigit(static_cast<unsigned char>(c)) != 0) {
            ++digits;
        } else if (c != '+' && c != ' ' && c != '-') {
            return false;
        }
    }
    return digits >= 6 && phone.size() <= 20;
}

bool isValidEmail(const std::string& email) {
    std::size_t at = email.find('@');
    if (at == std::string::npos || at == 0 ||
        email.find('@', at + 1) != std::string::npos) {
        return false;
    }
    // Domēnā nepieciešams punkts starp netukšām daļām.
    std::size_t dot = email.find('.', at + 1);
    if (dot == std::string::npos || dot == at + 1 || email.back() == '.') {
        return false;
    }
    return email.find_first_of(" \t\n\r|") == std::string::npos;
}

std::string getToday() {
    return formatCurrentTime("%Y-%m-%d");
}

std::string getNow() {
    return formatCurrentTime("%Y-%m-%d %H:%M");
}

std::string addDays(const std::string& date, int days) {
    if (!isValidDate(date)) {
        throw std::invalid_argument("Nederīgs datums: " + date);
    }
    std::tm moment{};
    moment.tm_year = std::stoi(date.substr(0, 4)) - 1900;
    moment.tm_mon = std::stoi(date.substr(5, 2)) - 1;
    moment.tm_mday = std::stoi(date.substr(8, 2)) + days;
    // Pusdienlaiks novērš problēmas ar vasaras/ziemas laika maiņu.
    moment.tm_hour = 12;
    moment.tm_isdst = -1;
    std::mktime(&moment);
    char buffer[16];
    std::strftime(buffer, sizeof(buffer), "%Y-%m-%d", &moment);
    return buffer;
}

std::string formatMoney(double amount) {
    std::ostringstream stream;
    stream << std::fixed << std::setprecision(2) << amount << " EUR";
    return stream.str();
}

std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line)) {
        throw InputEndedError();
    }
    // Simbols '|' tiek izmantots datu failos, tāpēc to nedrīkst saglabāt.
    std::replace(line.begin(), line.end(), '|', '/');
    return trim(line);
}

std::string readNonEmpty(const std::string& prompt) {
    while (true) {
        std::string line = readLine(prompt);
        if (!line.empty()) {
            return line;
        }
        std::cout << "Lauks nedrīkst būt tukšs.\n";
    }
}

int readInt(const std::string& prompt, int minValue, int maxValue) {
    while (true) {
        int value = 0;
        if (parseInt(readLine(prompt), value) && value >= minValue && value <= maxValue) {
            return value;
        }
        std::cout << "Ievadiet veselu skaitli no " << minValue << " līdz " << maxValue << ".\n";
    }
}

double readDouble(const std::string& prompt, double minValue) {
    while (true) {
        double value = 0.0;
        if (parseDouble(readLine(prompt), value) && value >= minValue) {
            return value;
        }
        std::cout << "Ievadiet skaitli, kas nav mazāks par " << minValue << ".\n";
    }
}

std::string readDate(const std::string& prompt) {
    while (true) {
        std::string line = readLine(prompt);
        if (isValidDate(line)) {
            return line;
        }
        std::cout << "Datums jāievada formātā GGGG-MM-DD, piemēram, 2026-03-15.\n";
    }
}

std::string readTime(const std::string& prompt) {
    while (true) {
        std::string line = readLine(prompt);
        if (isValidTime(line)) {
            return line;
        }
        std::cout << "Laiks jāievada formātā HH:MM, piemēram, 18:30.\n";
    }
}

std::string readPhone(const std::string& prompt) {
    while (true) {
        std::string line = readNonEmpty(prompt);
        if (isValidPhone(line)) {
            return line;
        }
        std::cout << "Tālrunim jāsatur vismaz 6 cipari (drīkst izmantot +, atstarpes un domuzīmes).\n";
    }
}

std::string readEmail(const std::string& prompt) {
    while (true) {
        std::string line = readLine(prompt);
        if (line.empty() || isValidEmail(line)) {
            return line;
        }
        std::cout << "E-pasta adrese nav korekta, piemēram, janis@piemers.lv.\n";
    }
}

bool readYesNo(const std::string& prompt) {
    while (true) {
        std::string answer = toLower(readLine(prompt + " (j/n): "));
        if (answer == "j" || answer == "jā" || answer == "ja") {
            return true;
        }
        if (answer == "n" || answer == "nē" || answer == "ne") {
            return false;
        }
        std::cout << "Atbildiet ar \"j\" vai \"n\".\n";
    }
}

}  // namespace Utils
