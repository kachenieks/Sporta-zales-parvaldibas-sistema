#include "MembershipPlan.h"

#include <iomanip>
#include <cmath>
#include <sstream>
#include <stdexcept>

#include "Utils.h"

namespace {

int checkDuration(int durationDays) {
    if (durationDays < 1 || durationDays > 3650) {
        throw std::invalid_argument("Derīguma ilgumam jābūt no 1 līdz 3650 dienām.");
    }
    return durationDays;
}

double checkPrice(double price) {
    // Cenas vērtībai jābūt galīgai un tā nedrīkst būt negatīva.
    if (!std::isfinite(price) || price < 0.0) {
        throw std::invalid_argument("Cena nav korekta.");
    }
    return price;
}

}  // namespace

MembershipPlan::MembershipPlan(int id, const std::string& name, int durationDays, double price)
    : id_(id),
      name_(Utils::cleanText(name, "Nosaukums")),
      durationDays_(checkDuration(durationDays)),
      price_(checkPrice(price)) {
    if (id <= 0) {
        throw std::invalid_argument("Identifikatoram jābūt pozitīvam skaitlim.");
    }
}

int MembershipPlan::getId() const { return id_; }

const std::string& MembershipPlan::getName() const { return name_; }

int MembershipPlan::getDurationDays() const { return durationDays_; }

double MembershipPlan::getPrice() const { return price_; }

void MembershipPlan::setName(const std::string& name) {
    name_ = Utils::cleanText(name, "Nosaukums");
}

void MembershipPlan::setDurationDays(int durationDays) {
    durationDays_ = checkDuration(durationDays);
}

void MembershipPlan::setPrice(double price) { price_ = checkPrice(price); }

std::string MembershipPlan::describe() const {
    return "[" + std::to_string(id_) + "] " + name_ + ", ilgums: " + std::to_string(durationDays_) +
           " d., cena: " + Utils::formatMoney(price_);
}

std::string MembershipPlan::toRecord() const {
    std::ostringstream price;
    price << std::fixed << std::setprecision(2) << price_;
    return Utils::joinStrings(
        {std::to_string(id_), name_, std::to_string(durationDays_), price.str()}, '|');
}

MembershipPlan MembershipPlan::fromRecord(const std::vector<std::string>& fields) {
    if (fields.size() != 4) {
        throw std::invalid_argument("Abonementa veida ierakstam jābūt 4 laukiem.");
    }
    return MembershipPlan(Utils::toInt(fields[0], "Veida ID"), fields[1],
                          Utils::toInt(fields[2], "Ilgums"), Utils::toDouble(fields[3], "Cena"));
}
