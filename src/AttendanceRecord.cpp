#include "AttendanceRecord.h"

#include <stdexcept>

#include "Utils.h"

AttendanceRecord::AttendanceRecord(int id, int clientId, const std::string& checkIn,
                                   const std::string& checkOut)
    : id_(id), clientId_(clientId), checkIn_(checkIn) {
    if (id <= 0 || clientId <= 0) {
        throw std::invalid_argument("Identifikatoriem jābūt pozitīviem skaitļiem.");
    }
    if (!Utils::isValidDateTime(checkIn_)) {
        throw std::invalid_argument("Ierašanās laiks nav korekts: " + checkIn_);
    }
    if (!checkOut.empty()) {
        setCheckOut(checkOut);
    }
}

int AttendanceRecord::getId() const { return id_; }

int AttendanceRecord::getClientId() const { return clientId_; }

const std::string& AttendanceRecord::getCheckIn() const { return checkIn_; }

const std::string& AttendanceRecord::getCheckOut() const { return checkOut_; }

std::string AttendanceRecord::getDate() const { return checkIn_.substr(0, 10); }

// Tukšs aiziešanas laiks nozīmē, ka apmeklējums vēl nav pabeigts.
bool AttendanceRecord::isInside() const { return checkOut_.empty(); }

void AttendanceRecord::setCheckOut(const std::string& checkOut) {
    if (!Utils::isValidDateTime(checkOut)) {
        throw std::invalid_argument("Aiziešanas laiks nav korekts: " + checkOut);
    }
    if (checkOut < checkIn_) {
        throw std::invalid_argument("Aiziešanas laiks nedrīkst būt agrāks par ierašanos.");
    }
    checkOut_ = checkOut;
}

std::string AttendanceRecord::describe() const {
    std::string text = "[" + std::to_string(id_) + "] ierašanās: " + checkIn_;
    text += isInside() ? ", vēl atrodas zālē" : ", aiziešana: " + checkOut_;
    return text;
}

std::string AttendanceRecord::toRecord() const {
    return Utils::joinStrings({std::to_string(id_), std::to_string(clientId_), checkIn_, checkOut_},
                              '|');
}

AttendanceRecord AttendanceRecord::fromRecord(const std::vector<std::string>& fields) {
    if (fields.size() != 4) {
        throw std::invalid_argument("Apmeklējuma ierakstam jābūt 4 laukiem.");
    }
    return AttendanceRecord(Utils::toInt(fields[0], "Apmeklējuma ID"),
                            Utils::toInt(fields[1], "Klienta ID"), fields[2], fields[3]);
}
