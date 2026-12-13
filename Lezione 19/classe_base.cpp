#include <iostream>
#include <stdexcept>

void prova(int caso) {
    if (caso == 1) throw std::invalid_argument("caso 1");
    if (caso == 2) throw std::out_of_range("caso 2");
    if (caso == 3) throw std::runtime_error("caso 3");
}
int main() {
    for (int caso = 1; caso <= 3; caso++) {
        try {
            prova(caso);
        } catch (const std::invalid_argument& e) {
            std::cout << "invalid_argument: " << e.what() << "\n";
        } catch (const std::exception& e) {
            std::cout << "exception: " << e.what() << "\n";
        }
    }
    return 0;
}