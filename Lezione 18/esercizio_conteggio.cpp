#include <iostream>
#include <map>
#include <vector>

int main() {
    // le prime 20 etichette di mnist_train.csv
    std::vector<int> etichette = {5, 0, 4, 1, 9, 2, 1, 3, 1, 4, 3, 5, 3, 6, 1, 7, 2, 8, 6, 9};
    std::map<int, int> conteggio;    // cifra -> quante volte compare
    // da completare:

    for (int e : etichette){
        conteggio[e]++;
    }


    // // altrimenti uso questo
    // for (int i = 0; i < etichette.size(); i++){
    //     conteggio[etichette[i]]++;
    // }

    // - con un for sulle etichette, aumentate di 1 conteggio[e] per ogni etichetta e;

    for (const auto& p : conteggio) {
        std::cout << p.first << ": " << p.second << " volte \n";
    }


    // - con un for sugli elementi di conteggio, coppie std::pair con first = cifra
    //   e second = volte, stampate per ogni cifra "cifra: volte";

    auto it = conteggio.find(9);

    if(it != conteggio.end()){
        std::cout << "il 9 compare " << it->second << " volte \n";

    }


    // - con find, cercate la cifra 9 e, se c'e', stampate "il 9 compare ... volte";


    std::cout << "Ci sono " << conteggio.size() << " cifre diverse \n";

    // - stampate quante cifre diverse ci sono, con size()
    return 0;
}