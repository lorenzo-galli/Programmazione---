#include <iostream>
#include <map>
#include <string>

int main() {
    std::map<std::string, double> config = {{"momentum", 0.9}, {"learning_rate", 0.01}};
    auto it = config.find("learnig_rate");
    if (it == config.end()) {
        std::cout << "chiave assente\n";
    }
    it = config.find("momentum");
    std::cout << it->first << " = " << it->second << "\n";   // chiave e valore della coppia
    for (const auto& p : config) {
        std::cout << p.first << " = " << p.second << "\n";
    }
    std::cout << config.size() << " chiavi\n";
    return 0;
}