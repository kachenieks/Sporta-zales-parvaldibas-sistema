#ifndef UTILS_H
#define UTILS_H

#include <stdexcept>
#include <string>
#include <vector>

/**
 * Palīgfunkcijas teksta apstrādei, datumiem un drošai lietotāja ievadei.
 */
namespace Utils {

/** Noņem atstarpes teksta sākumā un beigās. */
std::string trim(const std::string& text);

/** Pārvērš ASCII burtus mazajos (latviešu burti ar diakritiskajām zīmēm netiek mainīti). */
std::string toLower(const std::string& text);

/** Pārbauda, vai teksts satur meklējamo daļu, neņemot vērā ASCII burtu reģistru. */
bool containsIgnoreCase(const std::string& text, const std::string& part);

/** Sadala tekstu pa norādīto simbolu. Tukši lauki tiek saglabāti. */
std::vector<std::string> split(const std::string& text, char delimiter);

/** Saliek teksta laukus vienā tekstā, atdalot ar norādīto simbolu. */
std::string joinStrings(const std::vector<std::string>& values, char delimiter);

/** Saliek veselu skaitļu sarakstu vienā tekstā, atdalot ar norādīto simbolu. */
std::string joinInts(const std::vector<int>& values, char delimiter);

/** Notīra tekstu un pārbauda, ka tas nav tukšs un nesatur faila atdalītāju '|'. Met std::invalid_argument. */
std::string cleanText(const std::string& value, const std::string& fieldName);

}  // namespace Utils

#endif
