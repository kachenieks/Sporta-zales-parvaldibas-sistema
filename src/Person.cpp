#include "Person.h"

#include <stdexcept>

#include "Utils.h"

namespace {

std::string checkPhone(const std::string& phone) {
    std::string clean = Utils::cleanText(phone, "Tālruņa numurs");
    if (!Utils::isValidPhone(clean)) {
        throw std::invalid_argument("Tālruņa numurs nav korekts.");
    }
    return clean;
}

}  // namespace

Person::Person(int id, const std::string& firstName, const std::string& lastName,
               const std::string& phone)
    : id_(id),
      firstName_(Utils::cleanText(firstName, "Vārds")),
      lastName_(Utils::cleanText(lastName, "Uzvārds")),
      phone_(checkPhone(phone)) {
    if (id <= 0) {
        throw std::invalid_argument("Identifikatoram jābūt pozitīvam skaitlim.");
    }
}

int Person::getId() const { return id_; }

const std::string& Person::getFirstName() const { return firstName_; }

const std::string& Person::getLastName() const { return lastName_; }

const std::string& Person::getPhone() const { return phone_; }

std::string Person::getFullName() const { return firstName_ + " " + lastName_; }

void Person::setFirstName(const std::string& firstName) {
    firstName_ = Utils::cleanText(firstName, "Vārds");
}

void Person::setLastName(const std::string& lastName) {
    lastName_ = Utils::cleanText(lastName, "Uzvārds");
}

void Person::setPhone(const std::string& phone) { phone_ = checkPhone(phone); }

std::string Person::describe() const {
    return "[" + std::to_string(id_) + "] " + getFullName() + ", tālr.: " + phone_;
}

std::vector<std::string> Person::baseFields() const {
    // Abas apakšklases izmanto vienādu kopīgo lauku secību datu failos.
    return {std::to_string(id_), firstName_, lastName_, phone_};
}
