#include <iostream>
#include <string>

#include "GymSystem.h"
#include "Menu.h"
#include "Storage.h"
#include "Utils.h"

/**
 * Programmas ieejas punkts. Ielasa datus, parāda brīdinājumus par trūkstošiem vai bojātiem failiem,
 * palaiž izvēlni un beigās saglabā datus. Datu mapi var norādīt kā pirmo argumentu (pēc noklusējuma "data/").
 */
int main(int argc, char* argv[]) {
    Utils::setupConsole();
    std::string dataDirectory = (argc > 1) ? argv[1] : "data/";

    GymSystem gym;
    Storage storage(dataDirectory);

    LoadReport report = storage.load(gym);
    std::cout << "Sporta zāles pārvaldības sistēma\n";
    std::cout << "Ielasīti ieraksti: " << report.loadedRecords;
    if (report.skippedRecords > 0) {
        std::cout << ", izlaisti bojāti ieraksti: " << report.skippedRecords;
    }
    std::cout << "\n";
    for (const std::string& warning : report.warnings) {
        std::cout << "Brīdinājums: " << warning << "\n";
    }

    if (gym.getPlans().empty()) {
        gym.addDefaultPlans();
        std::cout << "Pievienoti standarta abonementu veidi.\n";
    }

    int exitCode = 0;
    try {
        Menu menu(gym, storage);
        menu.run();
        std::cout << "Programma tiek aizvērta.\n";
    } catch (const Utils::InputEndedError&) {
        std::cout << "\nIevade beigusies, programma tiek aizvērta.\n";
    } catch (const std::exception& error) {
        std::cout << "Neparedzēta kļūda: " << error.what() << "\n";
        exitCode = 1;
    }

    try {
        storage.save(gym);
        std::cout << "Dati saglabāti.\n";
    } catch (const std::exception& error) {
        std::cout << "Neizdevās saglabāt datus: " << error.what() << "\n";
        exitCode = 1;
    }
    return exitCode;
}
