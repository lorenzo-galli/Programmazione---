#include <algorithm>
#include <iostream>
#include <map>
#include <vector>

int main() {
    std::vector<int> etichette = {5, 0, 4, 1, 9, 2, 1, 3, 1, 4, 3, 5, 3, 6, 1, 7, 2, 8, 6, 9};
    std::map<int, int> conteggio;
    for (int e : etichette) {
        conteggio[e]++;
    }
    // da completare:
    auto max = std::max_element(conteggio.begin(), conteggio.end(), [](auto a, auto b){ return a.second < b.second; });

    std::cout << "La cifra " << max->first << " compare " << max->second << " volte. \n";

    // - con std::max_element sulle coppie di conteggio, e una lambda che confronta a.second
    //   e b.second, trovate la cifra piu' frequente e stampate "la cifra ... compare ... volte";

    int contato = std::count_if(conteggio.begin(), conteggio.end(), [](auto &p){ return p.second >= 3; });
    std::cout << contato << " cifre compaiono almeno 3 volte \n";


    // - con std::count_if, e una lambda che restituisce p.second >= 3, contate le cifre che
    //   compaiono almeno 3 volte, e stampate "... cifre compaiono almeno 3 volte";

    std::sort(etichette.begin(), etichette.end(), [](auto a, auto b){ return a > b; });


    for (int e : etichette) {
        std::cout << e << "\n";
    }


    // - con std::sort e una lambda, ordinate etichette in ordine decrescente, e stampatele
    return 0;
}