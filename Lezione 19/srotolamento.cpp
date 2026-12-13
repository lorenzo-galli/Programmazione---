#include <iostream>
#include <stdexcept>

struct Traccia {
    int n;
    Traccia(int i) : n(i) { std::cout << "creo " << n << "\n"; }
    ~Traccia() { std::cout << "distruggo " << n << "\n"; }
};
void livello2() {
    Traccia t(2);
    throw std::runtime_error("errore nel livello 2");
}
void livello1() {
    Traccia t(1);
    livello2();
}
int main() {
    try {
        livello1();
    } catch (const std::runtime_error& e) {
        std::cout << "ricevuto: " << e.what() << "\n";
    }
    return 0;
}