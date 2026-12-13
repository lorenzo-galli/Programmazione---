#include <iostream>
#include <stdexcept>

class Matrix {
private:
    int rows, cols;
    double* data;
public:
    Matrix(int r, int c) : rows(r), cols(c) {
        if (r <= 0 || c <= 0) {
            throw std::invalid_argument(
                "dimensioni non positive");
        }
        data = new double[rows * cols];
    }
    ~Matrix() {
        delete[] data;
        std::cout << "distruttore\n";
    }
};
int main() {
    try {
        Matrix m(0, 3);
        std::cout << "matrice creata\n";
    } catch (const std::invalid_argument& e) {
        std::cerr << "Errore: " << e.what() << "\n";
    }
    return 0;
}