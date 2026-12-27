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
