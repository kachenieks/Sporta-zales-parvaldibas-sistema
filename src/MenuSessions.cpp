#include <iostream>

#include "Menu.h"
#include "Utils.h"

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
