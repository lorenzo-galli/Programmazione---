#include <iostream>
#include <stdexcept>

void livello2() {
    std::cout << "livello2: inizio\n";
    throw std::runtime_error("errore nel livello 2");
    std::cout << "livello2: fine\n";
}
void livello1() {
    std::cout << "livello1: inizio\n";
    livello2();
    std::cout << "livello1: fine\n";
}
int main() {
    try {
        livello1();
        std::cout << "main: dopo livello1\n";
    } catch (const std::runtime_error& e) {
        std::cout << "main: " << e.what() << "\n";
    }
    return 0;
}