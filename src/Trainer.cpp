#include "Trainer.h"

#include <stdexcept>

#include "Utils.h"

Trainer::Trainer(int id, const std::string& firstName, const std::string& lastName,
                 const std::string& phone, const std::string& specialization)
    : Person(id, firstName, lastName, phone),
      specialization_(Utils::cleanText(specialization, "Specializācija")) {}

const std::string& Trainer::getSpecialization() const { return specialization_; }

void Trainer::setSpecialization(const std::string& specialization) {
    specialization_ = Utils::cleanText(specialization, "Specializācija");
}

std::string Trainer::getRole() const { return "Treneris"; }

std::string Trainer::describe() const {
    return Person::describe() + ", specializācija: " + specialization_;
}

std::string Trainer::toRecord() const {
    std::vector<std::string> fields = baseFields();
    fields.push_back(specialization_);
    return Utils::joinStrings(fields, '|');
}

Trainer Trainer::fromRecord(const std::vector<std::string>& fields) {
    if (fields.size() != 5) {
        throw std::invalid_argument("Trenera ierakstam jābūt 5 laukiem.");
    }
    return Trainer(Utils::toInt(fields[0], "Trenera ID"), fields[1], fields[2], fields[3],
                   fields[4]);
}
