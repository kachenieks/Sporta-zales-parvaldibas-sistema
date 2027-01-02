#include <cassert>
#include <limits>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>

#include "AttendanceRecord.h"
#include "Client.h"
#include "GymSystem.h"
#include "Membership.h"
#include "MembershipPlan.h"
#include "Storage.h"
#include "Trainer.h"
#include "TrainingSession.h"
#include "Utils.h"

namespace {

const char* const kTestDirectory = "tests/data/";

/** Pārbauda, ka darbība met std::invalid_argument. */
template <typename Action>
bool throwsInvalidArgument(Action action) {
    try {
        action();
    } catch (const std::invalid_argument&) {
        return true;
    }
    return false;
}

void removeTestFiles() {
    const char* names[] = {"plans.txt",       "clients.txt",  "trainers.txt",
                           "memberships.txt", "sessions.txt", "attendance.txt",};
    for (const char* name : names) {
        std::remove((std::string(kTestDirectory) + name).c_str());
    }
}

/** Sagatavo sistēmu ar vienu abonementa veidu, klientu un treneri. */
void fillBasicData(GymSystem& gym) {
    gym.createPlan("Mēneša", 30, 29.90);
    gym.createClient("Anna", "Ozola", "20000001", "anna@piemers.lv", "2026-01-01");
    gym.createTrainer("Pēteris", "Kalniņš", "29000002", "Joga");
}

void testUtilsText() {
    assert(Utils::trim("  teksts \t\n") == "teksts");
    assert(Utils::trim("   ").empty());
    assert(Utils::toLower("ABC def") == "abc def");
    assert(Utils::containsIgnoreCase("Jānis Bērziņš", "BĒRZ") == false);
    assert(Utils::containsIgnoreCase("Janis Berzins", "BERZ"));
    assert(Utils::containsIgnoreCase("abc", ""));

    std::vector<std::string> parts = Utils::split("a||c|", '|');
    assert(parts.size() == 4);
    assert(parts[1].empty() && parts[3].empty());
    assert(Utils::joinInts({1, 2, 3}, ',') == "1,2,3");
    assert(Utils::joinInts({}, ',').empty());
}

void testUtilsNumbers() {
    int number = 0;
    assert(Utils::parseInt(" 42 ", number) && number == 42);
    assert(!Utils::parseInt("12abc", number));
    assert(!Utils::parseInt("", number));
    assert(!Utils::parseInt("99999999999999", number));

    double value = 0.0;
    assert(Utils::parseDouble("12,5", value) && value == 12.5);
    assert(!Utils::parseDouble("abc", value));
    assert(!Utils::parseDouble("nan", value));
    assert(Utils::formatMoney(29.9) == "29.90 EUR");
    assert(throwsInvalidArgument([] { Utils::toInt("x", "Lauks"); }));
}

void testUtilsDates() {
    assert(Utils::isValidDate("2026-03-15"));
    assert(Utils::isValidDate("2028-02-29"));
    assert(!Utils::isValidDate("2027-02-29"));
    assert(!Utils::isValidDate("2026-13-01"));
    assert(!Utils::isValidDate("2026-04-31"));
    assert(!Utils::isValidDate("15.03.2026"));
    assert(!Utils::isValidDate(""));
    assert(Utils::isValidTime("00:00") && Utils::isValidTime("23:59"));
    assert(!Utils::isValidTime("24:00") && !Utils::isValidTime("12:60") && !Utils::isValidTime("9:30"));
    assert(Utils::isValidDateTime("2026-03-15 18:30"));
    assert(!Utils::isValidDateTime("2026-03-15T18:30"));

    assert(Utils::addDays("2026-01-31", 1) == "2026-02-01");
    assert(Utils::addDays("2026-12-31", 1) == "2027-01-01");
    assert(Utils::addDays("2028-02-28", 1) == "2028-02-29");
    assert(Utils::addDays("2026-03-01", -1) == "2026-02-28");
    assert(Utils::addDays("2026-01-01", 29) == "2026-01-30");
    assert(throwsInvalidArgument([] { Utils::addDays("slikts", 1); }));
    assert(Utils::isValidDate(Utils::getToday()));
    assert(Utils::isValidDateTime(Utils::getNow()));
}

void testUtilsValidation() {
    assert(Utils::isValidPhone("+371 20000001"));
    assert(!Utils::isValidPhone("123"));
    assert(!Utils::isValidPhone("2000abcd0001"));
    assert(Utils::isValidEmail("a@b.lv"));
    assert(!Utils::isValidEmail("a@blv"));
    assert(!Utils::isValidEmail("@b.lv"));
    assert(!Utils::isValidEmail("a@@b."));
    assert(!Utils::isValidEmail("a@.lv"));
    assert(!Utils::isValidEmail("a@b."));
    assert(!Utils::isValidEmail("a@b.lv\t"));
    assert(Utils::isValidEmail("anna.ozola@piemers.lv"));
    assert(Utils::cleanText("  Jānis ", "Vārds") == "Jānis");
    assert(throwsInvalidArgument([] { Utils::cleanText("   ", "Vārds"); }));
    assert(throwsInvalidArgument([] { Utils::cleanText("a|b", "Vārds"); }));
}

void testClient() {
    Client client(1, " Jānis ", "Bērziņš", "20000000", "janis@piemers.lv", "2026-02-10");
    assert(client.getId() == 1);
    assert(client.getFirstName() == "Jānis");
    assert(client.getFullName() == "Jānis Bērziņš");
    assert(client.getRole() == "Klients");

    // Pārbaude, ka darbojas polimorfisms caur bāzes klases atsauci.
    const Person& person = client;
    assert(person.getRole() == "Klients");
    assert(person.toRecord() == "1|Jānis|Bērziņš|20000000|janis@piemers.lv|2026-02-10");

    Client copy = Client::fromRecord(Utils::split(client.toRecord(), '|'));
    assert(copy.getEmail() == client.getEmail());
    assert(copy.getRegistrationDate() == "2026-02-10");

    client.setPhone("+371 29999999");
    assert(client.getPhone() == "+371 29999999");
    assert(throwsInvalidArgument([&client] { client.setPhone("12"); }));
    assert(client.getPhone() == "+371 29999999");
    assert(throwsInvalidArgument([&client] { client.setFirstName(""); }));
    assert(throwsInvalidArgument([&client] { client.setEmail("nav-epasts"); }));

    assert(throwsInvalidArgument([] { Client(0, "A", "B", "20000000", "", "2026-01-01"); }));
    assert(throwsInvalidArgument([] { Client(1, "A", "B", "20000000", "", "2026-02-30"); }));
    assert(throwsInvalidArgument([] { Client::fromRecord({"1", "A", "B"}); }));
    assert(throwsInvalidArgument([] { Client::fromRecord({"x", "A", "B", "20000000", "", "2026-01-01"}); }));
}

void testTrainer() {
    Trainer trainer(2, "Līga", "Ozola", "29000000", "Spēka treniņi");
    assert(trainer.getRole() == "Treneris");
    assert(trainer.getSpecialization() == "Spēka treniņi");
    const Person& person = trainer;
    assert(person.describe().find("Spēka treniņi") != std::string::npos);

    Trainer copy = Trainer::fromRecord(Utils::split(trainer.toRecord(), '|'));
    assert(copy.getId() == 2 && copy.getSpecialization() == "Spēka treniņi");
    assert(throwsInvalidArgument([] { Trainer(1, "A", "B", "29000000", " "); }));
    assert(throwsInvalidArgument([&trainer] { trainer.setSpecialization(""); }));
    assert(throwsInvalidArgument([] { Trainer::fromRecord({"1", "A"}); }));
}

void testMembershipPlanAndMembership() {
    MembershipPlan plan(1, "Mēneša", 30, 29.9);
    assert(plan.toRecord() == "1|Mēneša|30|29.90");
    MembershipPlan copy = MembershipPlan::fromRecord(Utils::split(plan.toRecord(), '|'));
    assert(copy.getDurationDays() == 30 && copy.getPrice() == 29.9);
    assert(throwsInvalidArgument([] { MembershipPlan(1, "X", 0, 5.0); }));
    assert(throwsInvalidArgument([] { MembershipPlan(1, "X", 30, -1.0); }));
    assert(throwsInvalidArgument([&plan] { plan.setPrice(-5.0); }));
    assert(plan.getPrice() == 29.9);

    Membership membership(1, 1, 1, "2026-03-01", "2026-03-30", 29.9);
    assert(membership.isActiveOn("2026-03-01"));
    assert(membership.isActiveOn("2026-03-30"));
    assert(!membership.isActiveOn("2026-02-28"));
    assert(!membership.isActiveOn("2026-03-31"));
    assert(throwsInvalidArgument([] { Membership(1, 1, 1, "2026-03-10", "2026-03-01", 5.0); }));
    assert(throwsInvalidArgument([] { Membership(1, 1, 1, "2026-03-01", "slikts", 5.0); }));
    Membership loaded = Membership::fromRecord(Utils::split(membership.toRecord(), '|'));
    assert(loaded.getEndDate() == "2026-03-30");
    assert(throwsInvalidArgument([] {
        MembershipPlan(1, "X", 30, std::numeric_limits<double>::quiet_NaN());
    }));
    assert(throwsInvalidArgument([&plan] {
        plan.setPrice(std::numeric_limits<double>::infinity());
    }));
    assert(throwsInvalidArgument([] {
        Membership(1, 1, 1, "2026-03-01", "2026-03-30",
                   std::numeric_limits<double>::quiet_NaN());
    }));
    assert(plan.getPrice() == 29.9);
}

void testTrainingSession() {
    TrainingSession session(1, "Joga", "2026-03-10", "18:00", 1, 2);
    assert(!session.isFull());
    session.addParticipant(10);
    session.addParticipant(11);
    assert(session.isFull() && session.getParticipantCount() == 2);
    assert(throwsInvalidArgument([&session] { session.addParticipant(12); }));
    assert(throwsInvalidArgument([&session] { session.addParticipant(10); }));
    assert(throwsInvalidArgument([&session] { session.setCapacity(1); }));

    session.removeParticipant(10);
    assert(!session.hasParticipant(10) && !session.isFull());
    assert(throwsInvalidArgument([&session] { session.removeParticipant(10); }));

    TrainingSession loaded = TrainingSession::fromRecord(Utils::split(session.toRecord(), '|'));
    assert(loaded.getParticipantCount() == 1 && loaded.hasParticipant(11));
    assert(throwsInvalidArgument([] { TrainingSession(1, "Joga", "2026-03-10", "25:00", 1, 5); }));
    assert(throwsInvalidArgument([] { TrainingSession(1, "Joga", "2026-03-10", "18:00", 1, 0); }));
    assert(throwsInvalidArgument([] { TrainingSession::fromRecord({"1", "Joga", "2026-03-10", "18:00", "1", "1", "a"}); }));
}

void testAttendanceRecord() {
    AttendanceRecord record(1, 1, "2026-03-10 10:00");
    assert(record.isInside());
    assert(record.getDate() == "2026-03-10");
    record.setCheckOut("2026-03-10 11:15");
    assert(!record.isInside());
    assert(throwsInvalidArgument([&record] { record.setCheckOut("2026-03-10 09:00"); }));
    assert(throwsInvalidArgument([] { AttendanceRecord(1, 1, "nekorekts"); }));

    AttendanceRecord loaded = AttendanceRecord::fromRecord(Utils::split(record.toRecord(), '|'));
    assert(loaded.getCheckOut() == "2026-03-10 11:15");
    AttendanceRecord open = AttendanceRecord::fromRecord(Utils::split("2|1|2026-03-11 10:00|", '|'));
    assert(open.isInside());
}

void testClientsInSystem() {
    GymSystem gym;
    int first = gym.createClient("Anna", "Ozola", "20000001", "", "2026-01-01");
    int second = gym.createClient("Jānis", "Bērziņš", "20000002", "janis@piemers.lv", "2026-01-02");
    assert(first == 1 && second == 2);
    assert(gym.searchClients("ozola").size() == 1);
    assert(!gym.searchClients("2").empty());
    assert(gym.searchClients("piemers.lv").size() == 1);
    assert(gym.searchClients("nekas").empty());
    assert(gym.searchClients("   ").empty());

    Client changed = *gym.findClient(first);
    changed.setPhone("20009999");
    gym.updateClient(changed);
    assert(gym.findClient(first)->getPhone() == "20009999");

    gym.removeClient(first);
    assert(gym.findClient(first) == nullptr);
    assert(throwsInvalidArgument([&gym, first] { gym.removeClient(first); }));
    // Jaunais ID nedrīkst atkārtot izdzēstā klienta ID.
    assert(gym.createClient("Eva", "Liepa", "20000003", "", "2026-01-03") == 3);
    assert(throwsInvalidArgument([&gym, &changed] { gym.addClient(changed); gym.addClient(changed); }));
}

void testMembershipsInSystem() {
    GymSystem gym;
    fillBasicData(gym);
    assert(!gym.hasActiveMembership(1, "2026-03-01"));
    assert(gym.getMembershipEnd(1).empty());

    gym.assignMembership(1, 1, "2026-03-01");
    assert(gym.getMembershipEnd(1) == "2026-03-30");
    assert(gym.hasActiveMembership(1, "2026-03-30"));
    assert(!gym.hasActiveMembership(1, "2026-03-31"));

    // Pagarināšana, kamēr abonements vēl ir derīgs, sākas nākamajā dienā pēc beigām.
    gym.extendMembership(1, 1, "2026-03-15");
    assert(gym.getMembershipEnd(1) == "2026-04-29");
    // Pagarināšana pēc beigām sākas no šodienas.
    gym.extendMembership(1, 1, "2026-06-01");
    assert(gym.getMembershipEnd(1) == "2026-06-30");
    assert(gym.getClientMemberships(1).size() == 3);
    assert(gym.countActiveMemberships("2026-03-10") == 1);
    assert(gym.countActiveMemberships("2026-05-20") == 0);

    assert(throwsInvalidArgument([&gym] { gym.assignMembership(99, 1, "2026-03-01"); }));
    assert(throwsInvalidArgument([&gym] { gym.assignMembership(1, 99, "2026-03-01"); }));
    assert(throwsInvalidArgument([&gym] { gym.assignMembership(1, 1, "2026-02-30"); }));
    assert(throwsInvalidArgument([&gym] { gym.removePlan(1); }));
    gym.createPlan("Dienas", 1, 5.0);
    gym.removePlan(2);
    assert(gym.findPlan(2) == nullptr);
}

void testRevenueAndPopularSessions() {
    GymSystem gym;
    fillBasicData(gym);
    gym.createPlan("Gada", 365, 249.0);
    gym.assignMembership(1, 1, "2026-03-01");
    gym.assignMembership(1, 2, "2026-03-01");
    assert(gym.getTotalRevenue() > 278.89 && gym.getTotalRevenue() < 278.91);
    assert(gym.getPlanRevenue(2) == 249.0);

    // Cenas maiņa nedrīkst mainīt jau saņemtos ieņēmumus.
    MembershipPlan plan = *gym.findPlan(1);
    plan.setPrice(100.0);
    gym.updatePlan(plan);
    assert(gym.getPlanRevenue(1) == 29.9);

    gym.createSession("Joga", "2026-03-10", "18:00", 1, 10);
    gym.createSession("Spēks", "2026-03-11", "18:00", 1, 10);
    gym.createSession("Joga", "2026-03-12", "18:00", 1, 10);
    gym.registerClient(1, 1);
    gym.registerClient(3, 1);
    gym.registerClient(2, 1);
    auto popular = gym.getPopularSessions(5);
    assert(popular.size() == 2);
    assert(popular[0].first == "Joga" && popular[0].second == 2);
    assert(gym.getPopularSessions(1).size() == 1);
}

void testTrainerSearch() {
    GymSystem gym;
    fillBasicData(gym);
    gym.createTrainer("Laura", "Kalnina", "20000003", "Pilates");
    assert(gym.searchTrainers("PILATES").size() == 1);
    auto byName = gym.searchTrainers("Laura");
    assert(byName.size() == 1 && byName.front()->getId() == 2);
    auto byId = gym.searchTrainers("1");
    assert(byId.size() == 1 && byId.front()->getId() == 1);
    assert(gym.searchTrainers("20000003").size() == 1);
    assert(gym.searchTrainers("neeksiste").empty());
    assert(gym.searchTrainers(" ").empty());
}

void testSessionsInSystem() {
    GymSystem gym;
    fillBasicData(gym);
    gym.createClient("Jānis", "Bērziņš", "20000002", "", "2026-01-02");
    gym.createTrainer("Laura", "Eglīte", "29000003", "Spēks");
    gym.assignMembership(1, 1, "2026-03-01");

    int sessionId = gym.createSession("Joga", "2026-03-10", "18:00", 1, 1);
    assert(throwsInvalidArgument([&gym] { gym.createSession("Cita", "2026-03-10", "18:00", 1, 5); }));
    assert(throwsInvalidArgument([&gym] { gym.createSession("Cita", "2026-03-10", "19:00", 99, 5); }));
    gym.createSession("Cita", "2026-03-10", "18:00", 2, 5);

    assert(throwsInvalidArgument([&gym, sessionId] { gym.registerClient(sessionId, 2); }));
    gym.registerClient(sessionId, 1);
    // Pārcelšana nedrīkst atstāt dalībnieku bez derīga abonementa.
    TrainingSession moved = *gym.findSession(sessionId);
    moved.setDate("2026-05-01");
    assert(throwsInvalidArgument([&gym, &moved] { gym.updateSession(moved); }));
    assert(gym.findSession(sessionId)->getDate() == "2026-03-10");
    assert(throwsInvalidArgument([&gym, sessionId] { gym.registerClient(sessionId, 1); }));
    assert(gym.findSession(sessionId)->isFull());
    gym.cancelRegistration(sessionId, 1);
    assert(gym.findSession(sessionId)->getParticipantCount() == 0);
    assert(throwsInvalidArgument([&gym, sessionId] { gym.cancelRegistration(sessionId, 1); }));

    // Klientam jābūt derīgam abonementam tieši nodarbības datumā.
    int lateSession = gym.createSession("Vēlāk", "2026-05-01", "10:00", 1, 5);
    assert(throwsInvalidArgument([&gym, lateSession] { gym.registerClient(lateSession, 1); }));

    assert(throwsInvalidArgument([&gym, sessionId] { gym.assignTrainer(sessionId, 2); }));
    gym.assignTrainer(lateSession, 2);
    assert(gym.findSession(lateSession)->getTrainerId() == 2);

    assert(throwsInvalidArgument([&gym] { gym.removeTrainer(1); }));
    gym.removeSession(sessionId);
    gym.removeSession(lateSession);
    gym.removeTrainer(1);
    assert(gym.findTrainer(1) == nullptr);
}

void testRemoveClientCascade() {
    GymSystem gym;
    fillBasicData(gym);
    gym.assignMembership(1, 1, "2026-03-01");
    int sessionId = gym.createSession("Joga", "2026-03-10", "18:00", 1, 5);
    gym.registerClient(sessionId, 1);
    gym.checkIn(1, "2026-03-10 17:30");

    gym.removeClient(1);
    assert(gym.getMemberships().empty());
    assert(gym.getAttendance().empty());
    assert(gym.findSession(sessionId)->getParticipantCount() == 0);
    assert(gym.getTotalRevenue() == 0.0);
}

void testAttendanceInSystem() {
    GymSystem gym;
    fillBasicData(gym);
    assert(throwsInvalidArgument([&gym] { gym.checkIn(1, "2026-03-10 10:00"); }));
    gym.assignMembership(1, 1, "2026-03-01");
    gym.checkIn(1, "2026-03-10 10:00");
    assert(throwsInvalidArgument([&gym] {
        gym.addAttendance(AttendanceRecord(99, 1, "2026-03-10 10:05"));
    }));
    assert(gym.getClientsInside().size() == 1);
    assert(gym.getClientsInside().size() == 1);
    assert(throwsInvalidArgument([&gym] { gym.checkIn(1, "2026-03-10 10:05"); }));
    assert(throwsInvalidArgument([&gym] { gym.checkIn(1, "slikts laiks"); }));
    assert(throwsInvalidArgument([&gym] { gym.checkIn(77, "2026-03-10 10:00"); }));

    gym.checkOut(1, "2026-03-10 11:30");
    assert(gym.getClientsInside().empty());
    assert(throwsInvalidArgument([&gym] { gym.checkOut(1, "2026-03-10 12:00"); }));

    gym.checkIn(1, "2026-03-11 10:00");
    assert(gym.getClientAttendance(1).size() == 2);
    assert(gym.getAttendance().size() == 2);
    assert(gym.getAttendanceByDate("2026-03-10").size() == 1);
    assert(gym.getAttendanceByDate("2026-03-11").size() == 1);
    assert(gym.getAttendanceByDate("2026-03-12").empty());
    assert(throwsInvalidArgument([&gym] { gym.getAttendanceByDate("2026-02-30"); }));
    // Pēc abonementa beigām ieeja nav atļauta.
    gym.checkOut(1, "2026-03-11 11:00");
    assert(throwsInvalidArgument([&gym] { gym.checkIn(1, "2026-04-15 10:00"); }));
}

void testStorageRoundTrip() {
    removeTestFiles();
    GymSystem gym;
    fillBasicData(gym);
    gym.assignMembership(1, 1, "2026-03-01");
    int sessionId = gym.createSession("Joga", "2026-03-10", "18:00", 1, 5);
    gym.registerClient(sessionId, 1);
    gym.checkIn(1, "2026-03-10 17:30");

    Storage storage(kTestDirectory);
    storage.save(gym);

    GymSystem loaded;
    LoadReport report = storage.load(loaded);
    assert(report.skippedRecords == 0);
    assert(report.warnings.empty());
    assert(report.loadedRecords == 6);
    assert(loaded.getClients().size() == 1);
    assert(loaded.findClient(1)->getEmail() == "anna@piemers.lv");
    assert(loaded.getTrainers().size() == 1);
    assert(loaded.getMembershipEnd(1) == "2026-03-30");
    assert(loaded.findSession(sessionId)->hasParticipant(1));
    assert(loaded.getClientsInside().size() == 1);
    // Pēc ielasīšanas jaunie ID turpina numerāciju.
    assert(loaded.createClient("Jauns", "Klients", "20000009", "", "2026-03-01") == 2);
    removeTestFiles();
}

void testStorageMissingFiles() {
    removeTestFiles();
    GymSystem gym;
    Storage storage(kTestDirectory);
    LoadReport report = storage.load(gym);
    assert(report.loadedRecords == 0);
    assert(report.warnings.size() == 6);
    assert(gym.getClients().empty());
}

void testStorageCorruptedRecords() {
    removeTestFiles();
    {
        std::ofstream clients(std::string(kTestDirectory) + "clients.txt");
        clients << "1|Anna|Ozola|20000001||2026-01-01\n";
        clients << "šis nav korekts ieraksts\n";
        clients << "\n";
        clients << "2|Jānis|Bērziņš|abc||2026-01-01\n";
        clients << "x|Eva|Liepa|20000003||2026-01-01\n";
        clients << "1|Dublikāts|Klients|20000004||2026-01-01\n";
        clients << "3|Marta|Kalniņa|20000005||2026-01-01\r\n";
        std::ofstream memberships(std::string(kTestDirectory) + "memberships.txt");
        memberships << "1|1|1|2026-03-01|2026-03-30|29.90\n";
        memberships << "2|1|1|2026-03-01|2026-03-30|29.90\n";
        std::ofstream plans(std::string(kTestDirectory) + "plans.txt");
        plans << "1|Mēneša|30|29.90\n";
    }
    GymSystem gym;
    Storage storage(kTestDirectory);
    LoadReport report = storage.load(gym);
    assert(gym.getClients().size() == 2);
    assert(gym.findClient(1)->getFirstName() == "Anna");
    assert(gym.findClient(3) != nullptr);
    // 4 bojātas klientu rindas.
    assert(report.skippedRecords == 4);
    assert(gym.getMemberships().size() == 2);
    removeTestFiles();
}

void testStorageUnwritableDirectory() {
    GymSystem gym;
    Storage storage("tests/neeksistejosa_mape/");
    bool failed = false;
    try {
        storage.save(gym);
    } catch (const std::runtime_error&) {
        failed = true;
    }
    assert(failed);
}

}  // namespace

int main() {
    testUtilsText();
    testUtilsNumbers();
    testUtilsDates();
    testUtilsValidation();
    testClient();
    testTrainer();
    testMembershipPlanAndMembership();
    testTrainingSession();
    testAttendanceRecord();
    testClientsInSystem();
    testMembershipsInSystem();
    testRevenueAndPopularSessions();
    testSessionsInSystem();
    testTrainerSearch();
    testRemoveClientCascade();
    testAttendanceInSystem();
    testStorageRoundTrip();
    testStorageMissingFiles();
    testStorageCorruptedRecords();
    testStorageUnwritableDirectory();
    std::cout << "Visi testi veiksmīgi izpildīti.\n";
    return 0;
}
