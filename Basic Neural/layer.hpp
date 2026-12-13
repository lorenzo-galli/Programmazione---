#ifndef LAYER_HPP
#define LAYER_HPP

#include "eigen_wrap.hpp"
#include <iostream>
#include <string>


enum class InitType   { HE, XAVIER };            // come inizializzare i pesi (Laboratorio 08)
enum class DistroType { UNIFORM, GAUSSIAN };

// Task 2, da completare: Layer diventa un template sul tipo dei numeri, ntype.


// - al posto di <Eigen/Dense> includete "eigen_wrap.hpp", che definisce Matrix<ntype>; - fatto
// - davanti a class Layer scrivete la riga del template, con il parametro ntype;

// - aggiungete un attributo protected, outputs, di tipo Matrix<ntype>;
// - forward riceve un const Matrix<ntype>& e restituisce un Matrix<ntype>&

template <typename ntype>
class Layer {
    protected: 
        Matrix<ntype> outputs;
    public:
        virtual ~Layer() {}
        virtual Matrix<ntype>& forward(const Matrix<ntype>& input) = 0;
        virtual std::string get_type() const = 0;
        virtual void save_config(std::ostream& os) const {}
        virtual void save_weights(std::ostream& os) const {}
        virtual void load_weights(std::istream& is) {}
};
#endif
