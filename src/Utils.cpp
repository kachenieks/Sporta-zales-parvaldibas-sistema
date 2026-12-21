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

std::string formatMoney(double amount) {
    std::ostringstream stream;
    stream << std::fixed << std::setprecision(2) << amount << " EUR";
    return stream.str();
}

}  // namespace Utils
