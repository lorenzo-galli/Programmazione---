#include <iostream>
#include <stdexcept>
#include <string>

int leggi_intero(const std::string& testo, int riga) {
    try {
        return std::stoi(testo);
    } catch (const std::exception&) {   // senza nome: non si usa
        throw std::runtime_error("riga " + std::to_string(riga)
            + " del file: non convertibile '" + testo + "'");
    }
}
int main() {
    try {
        std::cout << leggi_intero("784", 1) << "\n";
        std::cout << leggi_intero("sette", 2) << "\n";
    } catch (const std::runtime_error& e) {
        std::cout << "Errore: " << e.what() << "\n";
    }
    return 0;
}