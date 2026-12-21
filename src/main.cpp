#include <iostream>

#include "Utils.h"

int main() {
    Utils::setupConsole();
    std::cout << "Sporta zāles pārvaldības sistēma\n";
    std::cout << "Mācību kontrolpunkts. Modeļu pārbaudei palaidiet make test.\n";
    return 0;
}
