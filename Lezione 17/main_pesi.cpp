#include <iostream>
#include "pesi.hpp"

int main() {
    Pesi<float> f(128, 784);
    std::cout << f.quanti() << " pesi\n";
    return 0;
}