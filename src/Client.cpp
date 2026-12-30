#include "Client.h"

#include <stdexcept>

#include "Utils.h"

namespace {

std::string checkEmail(const std::string& email) {
    std::string clean = Utils::trim(email);
    // E-pasts nav obligāts, bet aizpildīto adresi validējam.
    if (clean.empty()) {
        return clean;
    }
    if (!Utils::isValidEmail(clean)) {
        throw std::invalid_argument("E-pasta adrese nav korekta.");
    }
    return clean;
}

}  // namespace

Client::Client(int id, const std::string& firstName, const std::string& lastName,
               const std::string& phone, const std::string& email,
               const std::string& registrationDate)
    : Person(id, firstName, lastName, phone), email_(checkEmail(email)),
      registrationDate_(registrationDate) {
    if (!Utils::isValidDate(registrationDate_)) {
        throw std::invalid_argument("Reģistrācijas datums nav korekts: " + registrationDate_);
    }
}

const std::string& Client::getEmail() const { return email_; }

const std::string& Client::getRegistrationDate() const { return registrationDate_; }

void Client::setEmail(const std::string& email) { email_ = checkEmail(email); }

std::string Client::getRole() const { return "Klients"; }

std::string Client::describe() const {
    std::string text = Person::describe();
    if (!email_.empty()) {
        text += ", e-pasts: " + email_;
    }
    text += ", reģistrēts: " + registrationDate_;
    return text;
}

std::string Client::toRecord() const {
    // Kopīgajiem personas laukiem pievienojam tikai klientam raksturīgos datus.
    std::vector<std::string> fields = baseFields();
    fields.push_back(email_);
    fields.push_back(registrationDate_);
    return Utils::joinStrings(fields, '|');
}

Client Client::fromRecord(const std::vector<std::string>& fields) {
    if (fields.size() != 6) {
        throw std::invalid_argument("Klienta ierakstam jābūt 6 laukiem.");
    }
    return Client(Utils::toInt(fields[0], "Klienta ID"), fields[1], fields[2], fields[3],
                  fields[4], fields[5]);
}
