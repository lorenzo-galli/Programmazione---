#include <iostream>
#include <vector>

int main() {
    std::vector<double> v = {1.5, 2.5, 3.5};
    for (std::vector<double>::iterator it = v.begin(); it != v.end(); ++it) {
        std::cout << *it << " ";
    }
    std::cout << "\n";
    for (auto it = v.begin(); it != v.end(); ++it) {
        *it = 2 * *it;
    }
    std::cout << v[0] << " " << v[1] << " " << v[2] << "\n";
    return 0;
}