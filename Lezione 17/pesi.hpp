#ifndef PESI_HPP
#define PESI_HPP
#include <vector>

template <typename T>
class Pesi {
private:
    std::vector<T> w_;
public:
    Pesi(int Nn, int Ni);
    int quanti() const;

};

template <typename T>
Pesi<T>::Pesi(int Nn, int Ni) : w_(Nn * Ni) {}

template <typename T>
int Pesi<T>::quanti() const { return w_.size(); }

#endif