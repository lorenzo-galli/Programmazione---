#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::vector<int> v = {5, 0, 4, 1, 9, 2, 1, 3};
    std::sort(v.begin(), v.end());
    for (int x : v) std::cout << x << " ";
    std::cout << "\n";
    auto it = std::find(v.begin(), v.end(), 4);
    std::cout << it - v.begin() << "\n";
    std::cout << std::count(v.begin(), v.end(), 1)
              << "\n";
    std::cout << *std::max_element(v.begin(), v.end())
              << "\n";
    return 0;
}