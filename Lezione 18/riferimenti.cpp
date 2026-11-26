#include <iostream>
#include <memory>
#include <vector>
#include "layers.hpp"     // quello della Lezione 16, copiato in LEZIONE_18

int main() {
    std::vector<double> v = {1.5, 2.5, 3.5};
    for (double x : v) x = 2 * x;
    for (double& x : v) x = 2 * x;
    for (const double& x : v) std::cout << x << " ";
    std::cout << "\n";

    std::vector<std::unique_ptr<DenseLayer>> rete;
    rete.push_back(std::make_unique<DenseLayer>(128, 784));
    rete.push_back(std::make_unique<DenseLayer>(10, 128));
    for (const auto& d : rete) std::cout << d->numero_pesi() << " ";
    std::cout << "\n";
    return 0;
}