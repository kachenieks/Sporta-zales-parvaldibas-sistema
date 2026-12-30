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

LoadReport Storage::load(GymSystem& gym) const {
    LoadReport report;
    // Secība ir svarīga: ieraksti atsaucas uz klientiem, treneriem un abonementu veidiem.
    loadFile(kPlansFile, report, [&gym](const std::vector<std::string>& fields) {
        gym.addPlan(MembershipPlan::fromRecord(fields));
    });
    loadFile(kClientsFile, report, [&gym](const std::vector<std::string>& fields) {
        gym.addClient(Client::fromRecord(fields));
    });
    loadFile(kTrainersFile, report, [&gym](const std::vector<std::string>& fields) {
        gym.addTrainer(Trainer::fromRecord(fields));
    });
    loadFile(kMembershipsFile, report, [&gym](const std::vector<std::string>& fields) {
        gym.addMembership(Membership::fromRecord(fields));
    });
    loadFile(kSessionsFile, report, [&gym](const std::vector<std::string>& fields) {
        gym.addSession(TrainingSession::fromRecord(fields));
    });
    loadFile(kAttendanceFile, report, [&gym](const std::vector<std::string>& fields) {
        gym.addAttendance(AttendanceRecord::fromRecord(fields));
    });
    return report;
}

void Storage::save(const GymSystem& gym) const {
    saveLines(kPlansFile, toLines(gym.getPlans()));
    saveLines(kClientsFile, toLines(gym.getClients()));
    saveLines(kTrainersFile, toLines(gym.getTrainers()));
    saveLines(kMembershipsFile, toLines(gym.getMemberships()));
    saveLines(kSessionsFile, toLines(gym.getSessions()));
    saveLines(kAttendanceFile, toLines(gym.getAttendance()));
}

void Storage::loadFile(const std::string& fileName, LoadReport& report,
                       const std::function<void(const std::vector<std::string>&)>& handler) const {
    std::ifstream input(pathFor(fileName));
    if (!input.is_open()) {
        report.warnings.push_back("Fails " + fileName + " netika atrasts, tiks izmantoti tukši dati.");
        return;
    }
    std::string line;
    int lineNumber = 0;
    // Viena bojāta rinda nedrīkst apturēt pārējo datu ielasīšanu.
    while (std::getline(input, line)) {
        ++lineNumber;
        line = Utils::trim(line);
        if (line.empty()) {
            continue;
        }
        try {
            handler(Utils::split(line, '|'));
            ++report.loadedRecords;
        } catch (const std::exception& error) {
            ++report.skippedRecords;
            report.warnings.push_back(fileName + ", " + std::to_string(lineNumber) +
                                      ". rindiņa izlaista: " + error.what());
        }
    }
}

void Storage::saveLines(const std::string& fileName, const std::vector<std::string>& lines) const {
    std::ofstream output(pathFor(fileName));
    if (!output.is_open()) {
        throw std::runtime_error("Neizdevās atvērt failu rakstīšanai: " + pathFor(fileName));
    }
    for (const std::string& line : lines) {
        output << line << '\n';
    }
    // Pārbaudām rakstīšanu arī pēc izvades bufera iztukšošanas.
    output.flush();
    if (!output) {
        throw std::runtime_error("Kļūda rakstot failā: " + pathFor(fileName));
    }
}
