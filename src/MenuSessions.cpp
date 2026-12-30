#include <iostream>

#include "Menu.h"
#include "Utils.h"

void Menu::sessionMenu() {
    while (true) {
        std::cout << "\nTreniņu nodarbības\n"
                  << "1. Izveidot nodarbību\n"
                  << "2. Nodarbību saraksts\n"
                  << "3. Rediģēt nodarbību\n"
                  << "4. Reģistrēt klientu nodarbībai\n"
                  << "5. Atcelt klienta reģistrāciju\n"
                  << "6. Nodarbības dalībnieki\n"
                  << "7. Dzēst nodarbību\n"
                  << "0. Atpakaļ\n";
        switch (Utils::readInt("Izvēle: ", 0, 7)) {
            case 1: safely([this] { createSession(); }); break;
            case 2: safely([this] { listSessions(); }); break;
            case 3: safely([this] { editSession(); }); break;
            case 4: safely([this] { registerForSession(); }); break;
            case 5: safely([this] { cancelRegistration(); }); break;
            case 6: safely([this] { showSessionParticipants(); }); break;
            case 7: safely([this] { deleteSession(); }); break;
            default: return;
        }
    }
}

void Menu::attendanceMenu() {
    while (true) {
        std::cout << "\nApmeklējumu uzskaite\n"
                  << "1. Reģistrēt klienta ierašanos\n"
                  << "2. Reģistrēt klienta aiziešanu\n"
                  << "3. Klienta apmeklējumu vēsture\n"
                  << "4. Šobrīd zālē esošie klienti\n"
                  << "5. Apmeklējumi pēc datuma\n"
                  << "0. Atpakaļ\n";
        switch (Utils::readInt("Izvēle: ", 0, 5)) {
            case 1: safely([this] { checkIn(); }); break;
            case 2: safely([this] { checkOut(); }); break;
            case 3: safely([this] { showClientAttendance(); }); break;
            case 4: safely([this] { showClientsInside(); }); break;
            case 5: safely([this] { showAttendanceByDate(); }); break;
            default: return;
        }
    }
}

void Menu::createSession() {
    if (gym_.getTrainers().empty()) {
        std::cout << "Vispirms jāpievieno vismaz viens treneris.\n";
        return;
    }
    listTrainers();
    const Trainer* trainer = askTrainer();
    if (trainer == nullptr) {
        return;
    }
    std::string title = Utils::readNonEmpty("Nodarbības nosaukums: ");
    std::string date = Utils::readDate("Datums (GGGG-MM-DD): ");
    std::string time = Utils::readTime("Laiks (HH:MM): ");
    int capacity = Utils::readInt("Dalībnieku limits (1-200): ", 1, 200);
    int id = gym_.createSession(title, date, time, trainer->getId(), capacity);
    std::cout << "Nodarbība izveidota, ID: " << id << "\n";
    saveData();
}

void Menu::listSessions() const {
    if (gym_.getSessions().empty()) {
        std::cout << "Nav neviena nodarbība.\n";
        return;
    }
    for (const TrainingSession& session : gym_.getSessions()) {
        std::cout << session.describe(trainerName(session.getTrainerId())) << "\n";
    }
}

void Menu::editSession() {
    const TrainingSession* session = askSession();
    if (session == nullptr) {
        return;
    }
    std::cout << "Atstājiet lauku tukšu, lai saglabātu pašreizējo vērtību.\n";
    // Rediģējam kopiju; oriģinālo nodarbību aizvietojam pēc pārbaužu izpildes.
    TrainingSession changed = *session;
    std::string value = Utils::readLine("Nosaukums [" + changed.getTitle() + "]: ");
    if (!value.empty()) {
        changed.setTitle(value);
    }
    value = Utils::readLine("Datums [" + changed.getDate() + "]: ");
    if (!value.empty()) {
        changed.setDate(value);
    }
    value = Utils::readLine("Laiks [" + changed.getTime() + "]: ");
    if (!value.empty()) {
        changed.setTime(value);
    }
    value = Utils::readLine("Limits [" + std::to_string(changed.getCapacity()) + "]: ");
    if (!value.empty()) {
        changed.setCapacity(Utils::toInt(value, "Limits"));
    }
    gym_.updateSession(changed);
    std::cout << "Nodarbība atjaunināta.\n";
    saveData();
}

void Menu::assignTrainerToSession() {
    const TrainingSession* session = askSession();
    if (session == nullptr) {
        return;
    }
    listTrainers();
    const Trainer* trainer = askTrainer();
    if (trainer == nullptr) {
        return;
    }
    gym_.assignTrainer(session->getId(), trainer->getId());
    std::cout << "Nodarbībai piesaistīts treneris " << trainer->getFullName() << ".\n";
    saveData();
}

void Menu::registerForSession() {
    const TrainingSession* session = askSession();
    if (session == nullptr) {
        return;
    }
    const Client* client = askClient();
    if (client == nullptr) {
        return;
    }
    gym_.registerClient(session->getId(), client->getId());
    std::cout << client->getFullName() << " reģistrēts nodarbībai \"" << session->getTitle()
              << "\".\n";
    saveData();
}

void Menu::cancelRegistration() {
    const TrainingSession* session = askSession();
    if (session == nullptr) {
        return;
    }
    const Client* client = askClient();
    if (client == nullptr) {
        return;
    }
    gym_.cancelRegistration(session->getId(), client->getId());
    std::cout << "Reģistrācija atcelta.\n";
    saveData();
}

void Menu::deleteSession() {
    const TrainingSession* session = askSession();
    if (session == nullptr) {
        return;
    }
    if (!Utils::readYesNo("Vai tiešām dzēst nodarbību \"" + session->getTitle() + "\"?")) {
        std::cout << "Dzēšana atcelta.\n";
        return;
    }
    gym_.removeSession(session->getId());
    std::cout << "Nodarbība dzēsta.\n";
    saveData();
}

void Menu::showSessionParticipants() const {
    const TrainingSession* session = askSession();
    if (session == nullptr) {
        return;
    }
    std::cout << session->describe(trainerName(session->getTrainerId())) << "\n";
    if (session->getParticipants().empty()) {
        std::cout << "Nodarbībai vēl nav reģistrētu dalībnieku.\n";
        return;
    }
    for (int clientId : session->getParticipants()) {
        const Client* client = gym_.findClient(clientId);
        if (client != nullptr) {
            std::cout << "  " << client->describe() << "\n";
        }
    }
}

void Menu::checkIn() {
    const Client* client = askClient();
    if (client == nullptr) {
        return;
    }
    // Ieeja tiek atļauta tikai tad, ja klientam šodien ir derīgs abonements.
    gym_.checkIn(client->getId(), Utils::getNow());
    std::cout << client->getFullName() << " ir ieradies. Abonements derīgs līdz "
              << gym_.getMembershipEnd(client->getId()) << ".\n";
    saveData();
}

void Menu::checkOut() {
    const Client* client = askClient();
    if (client == nullptr) {
        return;
    }
    gym_.checkOut(client->getId(), Utils::getNow());
    std::cout << client->getFullName() << " ir aizgājis.\n";
    saveData();
}

void Menu::showClientAttendance() const {
    const Client* client = askClient();
    if (client == nullptr) {
        return;
    }
    std::vector<const AttendanceRecord*> records = gym_.getClientAttendance(client->getId());
    if (records.empty()) {
        std::cout << "Klientam nav apmeklējumu.\n";
        return;
    }
    std::cout << "Apmeklējumu skaits: " << records.size() << "\n";
    for (const AttendanceRecord* record : records) {
        std::cout << record->describe() << "\n";
    }
}

void Menu::showAttendanceByDate() const {
    std::string date = Utils::readDate("Datums (GGGG-MM-DD): ");
    auto records = gym_.getAttendanceByDate(date);
    std::cout << "Apmeklējumu skaits: " << records.size() << "\n";
    for (const AttendanceRecord* record : records) {
        const Client* client = gym_.findClient(record->getClientId());
        if (client != nullptr) {
            std::cout << client->getFullName() << ": ";
        }
        std::cout << record->describe() << "\n";
    }
}

void Menu::showClientsInside() const {
    std::vector<const AttendanceRecord*> inside = gym_.getClientsInside();
    if (inside.empty()) {
        std::cout << "Šobrīd zālē neviena klienta nav.\n";
        return;
    }
    std::cout << "Šobrīd zālē: " << inside.size() << "\n";
    for (const AttendanceRecord* record : inside) {
        const Client* client = gym_.findClient(record->getClientId());
        std::cout << "  " << (client != nullptr ? client->getFullName() : "(nezināms klients)")
                  << ", ierašanās: " << record->getCheckIn() << "\n";
    }
}

void Menu::showStatistics() const {
    std::cout << "\nStatistika\n"
              << "Klientu skaits: " << gym_.getClients().size() << "\n"
              << "Treneru skaits: " << gym_.getTrainers().size() << "\n"
              << "Aktīvie abonementi šodien: " << gym_.countActiveMemberships(Utils::getToday())
              << "\n"
              << "Nodarbību skaits: " << gym_.getSessions().size() << "\n"
              << "Apmeklējumu skaits kopā: " << gym_.getAttendance().size() << "\n"
              << "Šobrīd zālē: " << gym_.getClientsInside().size() << "\n"
              << "Ieņēmumi no abonementiem kopā: " << Utils::formatMoney(gym_.getTotalRevenue())
              << "\n";

    std::cout << "Ieņēmumi pa abonementu veidiem:\n";
    for (const MembershipPlan& plan : gym_.getPlans()) {
        std::cout << "  " << plan.getName() << ": "
                  << Utils::formatMoney(gym_.getPlanRevenue(plan.getId())) << "\n";
    }

    std::cout << "Populārākās nodarbības (pēc reģistrāciju skaita):\n";
    auto popular = gym_.getPopularSessions(5);
    if (popular.empty()) {
        std::cout << "  Nav datu.\n";
    }
    for (const auto& entry : popular) {
        std::cout << "  " << entry.first << ": " << entry.second << "\n";
    }
}
