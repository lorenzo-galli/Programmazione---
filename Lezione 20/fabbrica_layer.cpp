#include <iostream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

class Layer {
public:
    virtual ~Layer() = default;
    virtual void stampa() const = 0;
};
class DenseLayer : public Layer {
    int Nnodes, Nin;
public:
    DenseLayer(int Nn, int Ni) : Nnodes(Nn), Nin(Ni) {}
    void stampa() const override {
        std::cout << "DenseLayer " << Nnodes << " x " << Nin << "\n";
    }
    static DenseLayer* create_from_stream(std::istream& is) {
        int nodes, in_features;
        is >> nodes >> in_features;
        return new DenseLayer(nodes, in_features);
    }
};
class SigmoidLayer : public Layer {
public:
    void stampa() const override { std::cout << "SigmoidLayer\n"; }
    static SigmoidLayer* create_from_stream(std::istream&) {   // senza nome: non si usa
        return new SigmoidLayer();
    }
};
Layer* create_layer(std::istream& is, const std::string& type) {
    if (type == "DenseLayer") return DenseLayer::create_from_stream(is);
    if (type == "SigmoidLayer") return SigmoidLayer::create_from_stream(is);
    throw std::runtime_error("tipo di layer sconosciuto: '" + type + "'");
}
int main() {
    std::stringstream file("DenseLayer 128 784 SigmoidLayer "
                           "DenseLayer 10 128 SigmoidLayer");
    std::vector<std::unique_ptr<Layer>> rete;
    std::string type;
    try {
        while (file >> type) {
            std::unique_ptr<Layer> l(create_layer(file, type));
            rete.push_back(std::move(l));
        }
    } catch (const std::runtime_error& e) {
        std::cerr << "Errore: " << e.what() << "\n";
        return 1;
    }
    for (const auto& l : rete) l->stampa();
    return 0;
}