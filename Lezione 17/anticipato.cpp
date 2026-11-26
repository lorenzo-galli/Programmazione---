#include <iostream>
#include "layers.hpp"

void costruisci(bool errore) {
    DenseLayer* d = new DenseLayer(128, 784);
    if (errore) {
        std::cerr << "Errore\n";
        return;
    }
    std::cout << d->numero_pesi() << " pesi\n";
    delete d;
}

int main() {
    costruisci(true);
    return 0;
}