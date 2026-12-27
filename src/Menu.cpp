#include "Menu.h"

#include <iostream>

#include "Utils.h"

Menu::Menu(GymSystem& gym, const Storage& storage) : gym_(gym), storage_(storage) {}

void Menu::safely(const std::function<void()>& action) const {
    try {
        action();
    } catch (const Utils::InputEndedError&) {
        throw;
    } catch (const std::exception& error) {
        std::cout << "Kļūda: " << error.what() << "\n";
    }
}

void Menu::saveData() const {
    try {
        storage_.save(gym_);
    } catch (const std::exception& error) {
        std::cout << "Brīdinājums: dati netika saglabāti. " << error.what() << "\n";
    }
}

const Client* Menu::askClient() const {
    int id = Utils::readInt("Klienta ID: ", 1, 2000000000);
    const Client* client = gym_.findClient(id);
    if (client == nullptr) {
        std::cout << "Klients ar ID " << id << " netika atrasts.\n";
    }
    return client;
}

const Trainer* Menu::askTrainer() const {
    int id = Utils::readInt("Trenera ID: ", 1, 2000000000);
    const Trainer* trainer = gym_.findTrainer(id);
    if (trainer == nullptr) {
        std::cout << "Treneris ar ID " << id << " netika atrasts.\n";
    }
    return trainer;
}

const MembershipPlan* Menu::askPlan() const {
    int id = Utils::readInt("Abonementa veida ID: ", 1, 2000000000);
    const MembershipPlan* plan = gym_.findPlan(id);
    if (plan == nullptr) {
        std::cout << "Abonementa veids ar ID " << id << " netika atrasts.\n";
    }
    return plan;
}

const TrainingSession* Menu::askSession() const {
    int id = Utils::readInt("Nodarbības ID: ", 1, 2000000000);
    const TrainingSession* session = gym_.findSession(id);
    if (session == nullptr) {
        std::cout << "Nodarbība ar ID " << id << " netika atrasta.\n";
    }
    return session;
}

std::string Menu::clientLine(const Client& client) const {
    std::string today = Utils::getToday();
    std::string line = client.describe();
    if (gym_.hasActiveMembership(client.getId(), today)) {
        line += " | abonements līdz " + gym_.getMembershipEnd(client.getId());
    } else {
        line += " | abonements nav derīgs";
    }
    return line;
}

std::string Menu::trainerName(int trainerId) const {
    const Trainer* trainer = gym_.findTrainer(trainerId);
    return trainer != nullptr ? trainer->getFullName() : "(nezināms treneris)";
}
