#include <cassert>
#include <iostream>
#include <stdexcept>
#include <string>

#include "Utils.h"

namespace {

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

}  // namespace

int main() {
    testUtilsText();
    testUtilsNumbers();
    std::cout << "Visi testi veiksmīgi izpildīti.\n";
    return 0;
}
