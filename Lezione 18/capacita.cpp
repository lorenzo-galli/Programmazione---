#include <iostream>
#include <vector>

// Capacità è quanto spazio ho allocato, size è quanto ne ho effettivamente utilizzato
// Aumenta in potenze di 2 lo spazio riservato copiando e cancellando la memoria allocata prima


int main() {
    std::vector<double> v;
    v.push_back(1.0);
    double& primo = v[0];

    for (int i = 0; i < 10; i++) {
        std::cout << v.size() << "/"
                  << v.capacity() << " ";
        v.push_back(0.1 * i);
    }
    std::cout << "\n";
    std::cout << primo << "\n"; // stavo accedendo a qualcosa liberato
    return 0;
}