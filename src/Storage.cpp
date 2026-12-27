#include "Storage.h"

#include <fstream>
#include <stdexcept>

#include "Utils.h"

namespace {

const char* const kPlansFile = "plans.txt";
const char* const kClientsFile = "clients.txt";
const char* const kTrainersFile = "trainers.txt";
const char* const kMembershipsFile = "memberships.txt";
const char* const kSessionsFile = "sessions.txt";
const char* const kAttendanceFile = "attendance.txt";

/** Pārvērš ierakstu sarakstu rindiņu sarakstā, izmantojot toRecord(). */
template <typename T>
std::vector<std::string> toLines(const std::vector<T>& items) {
    std::vector<std::string> lines;
    lines.reserve(items.size());
    for (const T& item : items) {
        lines.push_back(item.toRecord());
    }
    return lines;
}

}  // namespace

Storage::Storage(const std::string& directory) : directory_(directory) {
    if (!directory_.empty() && directory_.back() != '/' && directory_.back() != '\\') {
        directory_ += '/';
    }
}

std::string Storage::pathFor(const std::string& fileName) const { return directory_ + fileName; }

void Storage::save(const GymSystem& gym) const {
    saveLines(kPlansFile, toLines(gym.getPlans()));
    saveLines(kClientsFile, toLines(gym.getClients()));
    saveLines(kTrainersFile, toLines(gym.getTrainers()));
    saveLines(kMembershipsFile, toLines(gym.getMemberships()));
    saveLines(kSessionsFile, toLines(gym.getSessions()));
    saveLines(kAttendanceFile, toLines(gym.getAttendance()));
}

void Storage::saveLines(const std::string& fileName, const std::vector<std::string>& lines) const {
    std::ofstream output(pathFor(fileName));
    if (!output.is_open()) {
        throw std::runtime_error("Neizdevās atvērt failu rakstīšanai: " + pathFor(fileName));
    }
    for (const std::string& line : lines) {
        output << line << '\n';
    }
    output.flush();
    if (!output) {
        throw std::runtime_error("Kļūda rakstot failā: " + pathFor(fileName));
    }
}
