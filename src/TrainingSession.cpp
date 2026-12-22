#include "TrainingSession.h"

#include <algorithm>
#include <stdexcept>

#include "Utils.h"

namespace {

const int kMaxCapacity = 200;

int checkCapacity(int capacity) {
    if (capacity < 1 || capacity > kMaxCapacity) {
        throw std::invalid_argument("Dalībnieku limitam jābūt no 1 līdz 200.");
    }
    return capacity;
}

std::string checkDate(const std::string& date) {
    if (!Utils::isValidDate(date)) {
        throw std::invalid_argument("Nodarbības datums nav korekts: " + date);
    }
    return date;
}

std::string checkTime(const std::string& time) {
    if (!Utils::isValidTime(time)) {
        throw std::invalid_argument("Nodarbības laiks nav korekts: " + time);
    }
    return time;
}

}  // namespace

TrainingSession::TrainingSession(int id, const std::string& title, const std::string& date,
                                 const std::string& time, int trainerId, int capacity)
    : id_(id),
      title_(Utils::cleanText(title, "Nosaukums")),
      date_(checkDate(date)),
      time_(checkTime(time)),
      trainerId_(trainerId),
      capacity_(checkCapacity(capacity)) {
    if (id <= 0 || trainerId <= 0) {
        throw std::invalid_argument("Identifikatoriem jābūt pozitīviem skaitļiem.");
    }
}

int TrainingSession::getId() const { return id_; }

const std::string& TrainingSession::getTitle() const { return title_; }

const std::string& TrainingSession::getDate() const { return date_; }

const std::string& TrainingSession::getTime() const { return time_; }

int TrainingSession::getTrainerId() const { return trainerId_; }

int TrainingSession::getCapacity() const { return capacity_; }

const std::vector<int>& TrainingSession::getParticipants() const { return participants_; }

int TrainingSession::getParticipantCount() const {
    return static_cast<int>(participants_.size());
}

void TrainingSession::setTitle(const std::string& title) {
    title_ = Utils::cleanText(title, "Nosaukums");
}

void TrainingSession::setDate(const std::string& date) { date_ = checkDate(date); }

void TrainingSession::setTime(const std::string& time) { time_ = checkTime(time); }

void TrainingSession::setTrainerId(int trainerId) {
    if (trainerId <= 0) {
        throw std::invalid_argument("Trenera ID jābūt pozitīvam skaitlim.");
    }
    trainerId_ = trainerId;
}

void TrainingSession::setCapacity(int capacity) {
    checkCapacity(capacity);
    if (capacity < getParticipantCount()) {
        throw std::invalid_argument("Limits nevar būt mazāks par reģistrēto dalībnieku skaitu.");
    }
    capacity_ = capacity;
}
