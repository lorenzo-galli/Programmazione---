#include <cmath>
#include <iostream>

int livello2(double x) {
    if (x < 0) return -1;              // l'errore
    std::cout << std::sqrt(x) << "\n";
    return 0;
}
int livello1(double x) {
    if (livello2(x) < 0) return -1;    // lo passa su
    std::cout << "livello1: fine\n";
    return 0;
}
int main() {
    if (livello1(-4.0) < 0) std::cerr << "errore\n";
    return 0;
}