#include "Membership.h"

#include <iomanip>
#include <cmath>
#include <sstream>
#include <stdexcept>

#include "Utils.h"

Membership::Membership(int id, int clientId, int planId, const std::string& startDate,
                       const std::string& endDate, double pricePaid)
    : id_(id), clientId_(clientId), planId_(planId), startDate_(startDate), endDate_(endDate),
      pricePaid_(pricePaid) {
    if (id <= 0 || clientId <= 0 || planId <= 0) {
        throw std::invalid_argument("Identifikatoriem jābūt pozitīviem skaitļiem.");
    }
    if (!Utils::isValidDate(startDate_) || !Utils::isValidDate(endDate_)) {
        throw std::invalid_argument("Abonementa datumi nav korekti.");
    }
    // Datumi formātā GGGG-MM-DD pareizi salīdzinās kā teksts.
    if (endDate_ < startDate_) {
        throw std::invalid_argument("Beigu datums nedrīkst būt agrāks par sākuma datumu.");
    }
    if (!std::isfinite(pricePaid_) || pricePaid_ < 0.0) {
        throw std::invalid_argument("Samaksātā summa nav korekta.");
    }
}

int Membership::getId() const { return id_; }

int Membership::getClientId() const { return clientId_; }

int Membership::getPlanId() const { return planId_; }

const std::string& Membership::getStartDate() const { return startDate_; }

const std::string& Membership::getEndDate() const { return endDate_; }

double Membership::getPricePaid() const { return pricePaid_; }

bool Membership::isActiveOn(const std::string& date) const {
    // Abonements ir derīgs arī sākuma un beigu datumā.
    return date >= startDate_ && date <= endDate_;
}

std::string Membership::describe(const std::string& planName) const {
    return "[" + std::to_string(id_) + "] " + planName + ", " + startDate_ + " līdz " +
           endDate_ + ", samaksāts: " + Utils::formatMoney(pricePaid_);
}

std::string Membership::toRecord() const {
    // Failā saglabājam vēsturisko samaksāto cenu.
    std::ostringstream price;
    price << std::fixed << std::setprecision(2) << pricePaid_;
    return Utils::joinStrings({std::to_string(id_), std::to_string(clientId_),
                               std::to_string(planId_), startDate_, endDate_, price.str(),},
                              '|');
}

Membership Membership::fromRecord(const std::vector<std::string>& fields) {
    if (fields.size() != 6) {
        throw std::invalid_argument("Abonementa ierakstam jābūt 6 laukiem.");
    }
    return Membership(Utils::toInt(fields[0], "Abonementa ID"),
                      Utils::toInt(fields[1], "Klienta ID"),
                      Utils::toInt(fields[2], "Veida ID"), fields[3], fields[4],
                      Utils::toDouble(fields[5], "Samaksātā summa"));
}
