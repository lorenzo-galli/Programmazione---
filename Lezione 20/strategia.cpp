#include <iostream>
class Optimizer {
public:
    virtual ~Optimizer() = default;
    virtual void update(double& param, double grad) = 0;
};
class SDOptimizer : public Optimizer {
    double lr;
public:
    SDOptimizer(double learning_rate) : lr(learning_rate) {}
    void update(double& param, double grad) override {
        param -= lr * grad;
    }
};
class MomentumOptimizer : public Optimizer {
    double lr, mu;
    double v = 0.0;                  // la velocita'
public:
    MomentumOptimizer(double learning_rate, double coeff)
        : lr(learning_rate), mu(coeff) {}
    void update(double& param, double grad) override {
        v = mu * v - lr * grad;
        param += v;
    }
};
class Trainer {
    Optimizer* optimizer;            // non lo possiede
public:
    Trainer(Optimizer* opt) : optimizer(opt) {}
    double train(double w, int passi) {
        for (int n = 0; n < passi; n++) {
            // E(w) = 0.01 (w - 3)^2, con il minimo in w = 3
            double grad = 0.02 * (w - 3.0);
            optimizer->update(w, grad);
        }
        return w;
    }
};
int main() {
    SDOptimizer sd(0.5);
    MomentumOptimizer momentum(0.5, 0.9);
    Trainer t1(&sd);
    Trainer t2(&momentum);
    std::cout << "SD: " << t1.train(0.0, 100) << "\n";
    std::cout << "momentum: " << t2.train(0.0, 100) << "\n";
    return 0;
}