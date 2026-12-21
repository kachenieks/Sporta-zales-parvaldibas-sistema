#include <iostream>

int main() {
    static_assert(__cplusplus >= 201703L, "Nepieciešams C++17 vai jaunāks.");
    std::cout << "Sākotnējā kompilēšanas pārbaude veiksmīga.\n";
    return 0;
}
