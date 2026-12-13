#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

int leggi_etichetta(const std::string& riga, int numero) {
    std::stringstream ss(riga);
    std::string campo;
    std::getline(ss, campo, ',');
    int etichetta = 0;
    try {
        etichetta = std::stoi(campo);
    } catch (const std::exception&) {
        throw std::runtime_error("riga " + std::to_string(numero)
            + ": etichetta non numerica '" + campo + "'");
    }
    if (etichetta < 0 || etichetta > 9) {
        throw std::runtime_error("riga " + std::to_string(numero)
            + ": etichetta fuori da 0-9: " + campo);
    }
    return etichetta;
}
int main() {
    std::vector<std::string> righe = {"7,0,0,128", "2,0,255,0", "x,0,0,0", "12,0,0,0", "1,0,64,0"};
    int lette = 0;
    for (std::size_t i = 0; i < righe.size(); i++) {
        try {
            int e = leggi_etichetta(righe[i], i + 2);
            std::cout << "riga " << i + 2 << ": etichetta " << e << "\n";
            lette++;
        } catch (const std::runtime_error& err) {
            std::cout << "saltata: " << err.what() << "\n";
        }
    }
    std::cout << lette << " righe lette su " << righe.size() << "\n";
    return 0;
}