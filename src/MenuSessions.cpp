#include <iostream>

#include "Menu.h"
#include "Utils.h"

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
