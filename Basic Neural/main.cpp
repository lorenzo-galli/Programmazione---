#include <fstream>
#include <iostream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <chrono>

#include "randnumgen.hpp"
#include "parametricLayer.hpp"
#include "activation_layers.hpp"
#include "sequential.hpp"
#include "loss.hpp"
#include "optimizers.hpp"
#include "schedulers.hpp"


// LABORATORIO 09 - FUNZIONI

/*
// Laboratorio 09, Task 3: un DenseLayer in float
void prova_dense() {
    DenseLayer<float> d(128, 784);
    Matrix<float> x = Matrix<float>::Ones(784, 1);
    Matrix<float>& z = d.forward(x);
    std::cout << "DenseLayer<float>: uscita " << z.rows() << " x " << z.cols()
              << ", z(0) = " << z(0) << std::endl;
}

// Laboratorio 09, Task 4: le attivazioni in float
void prova_attivazioni() {
    Matrix<float> x = Matrix<float>::Zero(3, 1);
    x(0) = -2.0;
    x(2) = 2.0;
    SigmoidLayer<float> s;
    TanhLayer<float> t;
    std::cout << "sigmoide: " << s.forward(x).transpose() << std::endl;
    std::cout << "tanh:     " << t.forward(x).transpose() << std::endl;
}


// Laboratorio 09, Task 6: la stessa rete in float e in double
void confronto_precisione() {
    rng.seed(42);
    Sequential<float> rete32;
    rete32.add(std::make_unique<DenseLayer<float>>(128, 784));
    rete32.add(std::make_unique<SigmoidLayer<float>>());
    rete32.add(std::make_unique<DenseLayer<float>>(10, 128));
    rete32.add(std::make_unique<TanhLayer<float>>());

    rng.seed(42);                        // di nuovo: gli stessi pesi
    Sequential<double> rete64;
    rete64.add(std::make_unique<DenseLayer<double>>(128, 784));
    rete64.add(std::make_unique<SigmoidLayer<double>>());
    rete64.add(std::make_unique<DenseLayer<double>>(10, 128));
    rete64.add(std::make_unique<TanhLayer<double>>());

    Matrix<float> x32(784, 1);
    for (int i = 0; i < 784; i++) x32(i) = rng.ranf();
    Matrix<double> x64 = x32.cast<double>();   // lo stesso ingresso, in double

    Matrix<float>& y32 = rete32.forward(x32);
    Matrix<double>& y64 = rete64.forward(x64);
    double scarto = (y32.cast<double>() - y64).cwiseAbs().maxCoeff();
    std::cout << "scarto massimo float/double: " << scarto << std::endl;
}

// Laboratorio 09, Task 7 (facoltativo): il tempo in float e in double
// da completare: il tempo in ms di n forward della rete del Task 6, con elementi di tipo ntype:
// la rete con Sequential<ntype>, un ingresso Matrix<ntype>::Random(784, 1) e gli n forward
// misurati con std::chrono, come nel Task 4 del Laboratorio 07
template <typename ntype>
double tempo_forward(int n) {

    rng.seed(42);
    Sequential<ntype> rete32;
    rete32.add(std::make_unique<DenseLayer<ntype>>(128, 784));
    rete32.add(std::make_unique<SigmoidLayer<ntype>>());
    rete32.add(std::make_unique<DenseLayer<ntype>>(10, 128));
    rete32.add(std::make_unique<TanhLayer<ntype>>());

    
    Matrix<ntype> x = Matrix<ntype>::Random(784, 1);

    auto inizio = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < n; i++) {
        rete32.forward(x);
    }
    auto fine = std::chrono::high_resolution_clock::now();

    return std::chrono::duration<double, std::milli>(fine - inizio).count();
}

void prova_tempo() {
    double tf = tempo_forward<float>(10000);
    double td = tempo_forward<double>(10000);
    std::cout << "10000 forward: float " << tf << " ms, double " << td << " ms, rapporto "
              << td / tf << std::endl;
}
*/


/*


// LABORATORIO 10 - FUNZIONI


// Laboratorio 10, Task 3: la rete del Laboratorio 09, con std::make_unique
// da completare: al posto di ogni new, std::make_unique (Lezione 17); togliete // davanti a size()
void prova_rete() {
    Sequential<float> rete;
    rete.add(std::make_unique<DenseLayer<float>>(128, 784));
    rete.add(std::make_unique<SigmoidLayer<float>>());
    rete.add(std::make_unique<DenseLayer<float>>(10, 128, InitType::XAVIER, DistroType::UNIFORM));
    rete.add(std::make_unique<TanhLayer<float>>());
    std::cout << "rete: " << rete.size() << " layer" << std::endl;
    Matrix<float> x = Matrix<float>::Ones(784, 1);
    Matrix<float>& y = rete.forward(x);
    std::cout << "rete: uscita " << y.rows() << " x " << y.cols()
              << ", min " << y.minCoeff() << ", max " << y.maxCoeff() << std::endl;
}


// Laboratorio 10, Task 4: la loss
void prova_loss() {
    Matrix<float> p = Matrix<float>::Zero(3, 1);   // le uscite
    Matrix<float> t = Matrix<float>::Zero(3, 1);   // il bersaglio
    p(0) = 0.8;
    p(1) = 0.1;
    p(2) = 0.3;
    t(0) = 1.0;
    MSELoss<float> mse;
    std::cout << "E = " << mse.forward(p, t)
              << ", gradiente: " << mse.backward(p, t).transpose() << std::endl;
}

// Laboratorio 10, Task 5: l'ottimizzatore
void prova_ottimizzatore() {
    Matrix<float> w = Matrix<float>::Ones(2, 2);   // un parametro
    Matrix<float> g = Matrix<float>::Ones(2, 2);   // il suo gradiente
    SDOptimizer<float> sd(0.1);
    sd.update(w, g);
    std::cout << "w(0,0) = " << w(0, 0) << ", lr = " << sd.get_lr() << std::endl;
}

// Laboratorio 10, Task 6: lo scheduler
void prova_scheduler() {
    SDOptimizer<float> sd(0.1);
    fixedScheduler<float> fisso(&sd, 0.05);
    fisso.step(0);
    std::cout << "lr dell'ottimizzatore: " << sd.get_lr() << std::endl;
}

// Laboratorio 10, Task 7: le tre strategie, usate attraverso le classi base
void addestra(Matrix<float>& p, const Matrix<float>& t, Loss<float>* loss,
              Optimizer<float>* opt, Scheduler<float>* sch, int epoche) {
    for (int e = 0; e < epoche; e++) {
        sch->step(e);
        opt->update(p, loss->backward(p, t));
        std::cout << "epoca " << e << ": E = " << loss->forward(p, t) << std::endl;
    }
}

void prova_strategie() {
    Matrix<float> p = Matrix<float>::Zero(3, 1);   // i parametri da imparare
    Matrix<float> t = Matrix<float>::Zero(3, 1);
    t(0) = 1.0;
    MSELoss<float> mse;
    SDOptimizer<float> sd;
    fixedScheduler<float> fisso(&sd, 0.1);
    addestra(p, t, &mse, &sd, &fisso, 3);
}

// Laboratorio 10, Task 8 (facoltativo): quante epoche servono per arrivare a E < 1e-6
int epoche_necessarie(float eta) {
    Matrix<float> p = Matrix<float>::Zero(3, 1);
    Matrix<float> t = Matrix<float>::Zero(3, 1);
    t(0) = 1.0;
    MSELoss<float> mse;
    SDOptimizer<float> sd(eta);
    int n = 0;
    while (mse.forward(p, t) >= 1e-6 && n < 100) {
        sd.update(p, mse.backward(p, t));
        n++;
    }
    return n;
}

void prova_convergenza() {
    for (float eta : {0.1f, 0.2f, 0.3f, 0.4f}) {
        // la previsione: E_n = (1 - 2 eta)^(2n) < 1e-6
        double previste = std::ceil(std::log(1e-6) / (2 * std::log(std::fabs(1 - 2 * eta))));
        std::cout << "eta = " << eta << ": " << epoche_necessarie(eta)
                  << " epoche, previste " << previste << std::endl;
    }
}

*/




// LABORATORIO 11 - FUNZIONI


// la rete dei Laboratori 09 e 10
void costruisci_rete(Sequential<float>& rete) {
    rete.add(std::make_unique<DenseLayer<float>>(128, 784));
    rete.add(std::make_unique<SigmoidLayer<float>>());
    rete.add(std::make_unique<DenseLayer<float>>(10, 128, InitType::XAVIER, DistroType::UNIFORM));
    rete.add(std::make_unique<TanhLayer<float>>());
}

// Laboratorio 11, Task 2: un DenseLayer scritto su std::cout
void prova_layer() {
    rng.seed(42);
    DenseLayer<float> d(2, 3);
    std::cout << d.get_type() << "\n";
    d.save_config(std::cout);
    d.save_weights(std::cout);
}

// Laboratorio 11, Task 3: la rete scritta in un file
void prova_salvataggio() {
    rng.seed(42);
    Sequential<float> rete;
    costruisci_rete(rete);
    rete.save_model("modello.txt");
}

// Laboratorio 11, Task 4: un layer creato dalla sua configurazione
void prova_fabbrica() {
    std::stringstream ss("3 5");
    std::unique_ptr<Layer<float>> l(DenseLayer<float>::create_from_stream(ss));
    if (l == nullptr) {   // create_from_stream non ha ancora un corpo
        std::cout << "create_from_stream ha restituito nullptr\n";
        return;
    }
    std::cout << l->get_type() << ", configurazione: ";
    l->save_config(std::cout);
}

// Laboratorio 11, Task 5: salvare, ricaricare, confrontare
void prova_ricarica() {
    rng.seed(42);
    Sequential<float> rete;
    costruisci_rete(rete);
    Matrix<float> x = Matrix<float>::Ones(784, 1);
    Matrix<float> y1 = rete.forward(x);
    rete.save_model("modello.txt");

    Sequential<float> ricaricata;   // vuota: l'architettura la legge dal file
    ricaricata.load_model("modello.txt");
    std::cout << "layer ricaricati:";
    for (size_t i = 0; i < ricaricata.size(); i++)
        std::cout << " " << ricaricata.get_layer(i)->get_type();
    Matrix<float> y2 = ricaricata.forward(x);
    std::cout << "\nscarto massimo: " << (y1 - y2).cwiseAbs().maxCoeff() << std::endl;
    // std::cout << ricaricata.get_layer(10)->get_type(); ERRORE
}

// Laboratorio 11, Task 6 (facoltativo): la rete scritta con le cifre scelte
void salva_con_cifre(const Sequential<float>& rete, const std::string& nome, int cifre) {
    std::ofstream os(nome);
    os.precision(cifre);
    for (const auto& l : rete.get_layers()) {
        os << l->get_type() << "\n";
        l->save_config(os);
        l->save_weights(os);
    }
}

void prova_cifre() {
    rng.seed(42);
    Sequential<float> rete;
    costruisci_rete(rete);
    Matrix<float> x = Matrix<float>::Ones(784, 1);
    Matrix<float> y1 = rete.forward(x);
    for (int cifre : {6, 7, 8, 9}) {
        salva_con_cifre(rete, "cifre.txt", cifre);
        Sequential<float> ricaricata;
        ricaricata.load_model("cifre.txt");
        std::cout << cifre << " cifre: scarto "
                  << (y1 - ricaricata.forward(x)).cwiseAbs().maxCoeff() << std::endl;
    }
}

int main() {
    rng.seed(42);
    /*
    LAB 09
    prova_dense();             // Task 3
    prova_attivazioni();       // Task 4
    prova_rete();              // Task 5
    confronto_precisione();    // Task 6
    prova_tempo();             // Task 7 (facoltativo)
    */


    /*
    LAB 10
    prova_rete();              // Task 3
    prova_loss();             // Task 4    
    prova_ottimizzatore();    // Task 5
    prova_scheduler();        // Task 6
    prova_strategie();        // Task 7
    prova_convergenza();      // Task 8 (facoltativo)
    */



    try {
        prova_layer();         // Task 2
        prova_salvataggio();   // Task 3
        prova_fabbrica();      // Task 4
        prova_ricarica();      // Task 5
        prova_cifre();         // Task 6 (facoltativo)
    } catch (const std::exception& e) {
        std::cerr << "Errore: " << e.what() << "\n";
        return 1;
    }
    /*    
    LAB 11

    */
    return 0;
}
