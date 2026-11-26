#include <iostream>
#include <memory>
#include <random>
#include <utility>

struct Nodo {
    double dato;
    Nodo* su = nullptr;                      // il genitore: non lo possiede
    std::unique_ptr<Nodo> sinistra, destra;  // i figli: li possiede
    Nodo(double d) : dato(d) {}
};

// da completare: i passi dal nodo p alla radice; si sale con p = p->su finche' p->su non vale nullptr
int profondita(const Nodo* p) {
    return 0;
}

// da completare (Listato 16.5 del libro): attacca il nodo nuovo sotto il nodo vecchio.
// Se nuovo->dato <= vecchio->dato si va a sinistra, altrimenti a destra. Se da quella parte il figlio
// vale nullptr, il genitore di nuovo diventa vecchio, e nuovo si cede al figlio con std::move;
// altrimenti si chiama inserisci con std::move(nuovo) e il figlio, ottenuto con get().
void inserisci(std::unique_ptr<Nodo> nuovo, Nodo* vecchio) {
}
int main() {
    std::mt19937 motore(12345);
    std::uniform_real_distribution<double> uniforme(0.0, 1.0);
    const int R = 100;                                // alberi per ogni N
    for (int N = 100; N <= 10000; N *= 10) {
        double media = 0.0, massima = 0.0;
        for (int r = 0; r < R; r++) {                 // media su R realizzazioni
            std::unique_ptr<Nodo> radice = std::make_unique<Nodo>(uniforme(motore));
            int somma = 0;                            // la radice ha profondita' 0
            int hmax = 0;
            for (int i = 1; i < N; i++) {
                std::unique_ptr<Nodo> nuovo = std::make_unique<Nodo>(uniforme(motore));
                Nodo* p = nuovo.get();                // l'indirizzo, prima di cederlo
                inserisci(std::move(nuovo), radice.get());
                int h = profondita(p);
                somma += h;
                if (h > hmax) hmax = h;
            }
            media += static_cast<double>(somma) / N;
            massima += hmax;
        }                                             // qui radice distrugge l'albero
        std::cout << N << "  " << media / R << "  " << massima / R << "\n";
    }
    return 0;
}