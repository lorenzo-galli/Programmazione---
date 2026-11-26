#include <algorithm>
#include <cmath>
#include <iostream>
#include <vector>

int main() {
    std::vector<double> w = {0.42, -0.91, 0.05, 0.77};
    auto m = std::max_element(w.begin(), w.end(),
                              [](double a, double b) { return std::abs(a) < std::abs(b); });
    std::cout << "massimo in modulo: " << *m << "\n";    // -0.91
    std::sort(w.begin(), w.end(), [](double a, double b) {return std::abs(a) < std::abs(b);});
    for (double x : w) std::cout << x << " ";          // 0.77 0.42 0.05 -0.91
    std::cout << "\n";
    return 0;
}