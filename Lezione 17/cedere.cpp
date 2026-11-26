#include <iostream>
#include <memory>
#include <utility>
#include "layers.hpp"

int main() {
    std::unique_ptr<DenseLayer> a = std::make_unique<DenseLayer>(128, 784);
    std::unique_ptr<DenseLayer> b = std::move(a);
    std::cout << b->numero_pesi() << " pesi\n";
    if (a == nullptr) {
        std::cout << "a non possiede niente\n";
    }
    return 0;
}