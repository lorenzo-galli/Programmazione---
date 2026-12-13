#include <iostream>
#include <stdexcept>
#include <string>

struct Dati { double valori[100]; };
int leggi(const std::string& testo) {
    Dati* d = new Dati;
    int n = std::stoi(testo);   // lancia per "sette"
    delete d;
    return n;
}
int main() {
    try {
        std::cout << leggi("7") << "\n";
        std::cout << leggi("sette") << "\n";
    } catch (const std::exception& e) {
        std::cout << "Errore: " << e.what() << "\n";
    }
    return 0;
}