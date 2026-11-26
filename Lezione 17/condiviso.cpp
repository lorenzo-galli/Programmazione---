#include <iostream>
#include <memory>
#include "layers.hpp"

int main() {
    std::shared_ptr<DenseLayer> a = std::make_shared<DenseLayer>(128, 784);
    std::shared_ptr<DenseLayer> b = a;
    std::cout << a.use_count() << " proprietari\n";
    return 0;
}