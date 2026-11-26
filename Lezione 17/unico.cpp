#include <iostream>
#include <memory>
#include "layers.hpp"

void costruisci(bool errore) {
    std::unique_ptr<DenseLayer> d = std::make_unique<DenseLayer>(128, 784);
    if (errore) {
        std::cerr << "Errore\n";
        return;
    }
    std::cout << d->numero_pesi() << " pesi\n";
}

int main() {
    costruisci(true);
    costruisci(false);
    return 0;
}