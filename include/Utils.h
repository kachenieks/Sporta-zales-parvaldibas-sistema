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

/** Mēģina pārvērst tekstu veselā skaitlī. Atgriež false, ja teksts nav korekts skaitlis. */
bool parseInt(const std::string& text, int& result);

/** Mēģina pārvērst tekstu decimālskaitlī (pieņem gan punktu, gan komatu). */
bool parseDouble(const std::string& text, double& result);

/** Pārvērš tekstu veselā skaitlī vai met std::invalid_argument ar lauka nosaukumu. */
int toInt(const std::string& text, const std::string& fieldName);

/** Pārvērš tekstu decimālskaitlī vai met std::invalid_argument ar lauka nosaukumu. */
double toDouble(const std::string& text, const std::string& fieldName);

/** Pārbauda datumu formātā GGGG-MM-DD, ņemot vērā mēnešu garumus un garos gadus. */
bool isValidDate(const std::string& date);

/** Pārbauda laiku formātā HH:MM. */
bool isValidTime(const std::string& time);

/** Pārbauda datumu un laiku formātā GGGG-MM-DD HH:MM. */
bool isValidDateTime(const std::string& dateTime);

/** Pārbauda tālruņa numuru: tikai cipari, +, atstarpes un domuzīmes, vismaz 6 cipari. */
bool isValidPhone(const std::string& phone);

/** Pārbauda e-pasta adresi: teksts pirms '@', punkts pēc '@', bez atstarpēm. */
bool isValidEmail(const std::string& email);

/** Atgriež šodienas datumu formātā GGGG-MM-DD. */
std::string getToday();

/** Atgriež pašreizējo datumu un laiku formātā GGGG-MM-DD HH:MM. */
std::string getNow();

/** Pieskaita datumam norādīto dienu skaitu (var būt negatīvs). Met std::invalid_argument, ja datums nav korekts. */
std::string addDays(const std::string& date, int days);

/** Formatē summu ar diviem cipariem aiz komata un valūtu, piemēram, "29.90 EUR". */
std::string formatMoney(double amount);

}  // namespace Utils

#endif
