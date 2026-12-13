#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>

int conta_righe(const std::string& nome) {
    std::ifstream f(nome);
    if (!f.is_open())
        throw std::runtime_error("impossibile aprire " + nome);
    int n = 0;
    std::string riga;
    while (std::getline(f, riga)) n++;
    return n;
}
int main() {
    try {
        int n = conta_righe("mnist_test.csv");
        std::cout << "mnist_test.csv: " << n << " righe\n";
    } catch (const std::runtime_error& e) {
        std::cerr << "Errore: " << e.what() << "\n";
        return 1;
    }
    return 0;
}