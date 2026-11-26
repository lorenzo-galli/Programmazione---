#include <iostream>
#include <map>
#include <string>

int main() {
    std::map<std::string, double> config;
    config["learning_rate"] = 0.01;
    config["momentum"] = 0.9;
    std::cout << config["learning_rate"] << "\n";
    std::cout << config.size() << " chiavi\n";
    return 0;
}