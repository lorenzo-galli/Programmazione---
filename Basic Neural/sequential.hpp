#ifndef SEQUENTIAL_HPP
#define SEQUENTIAL_HPP

#include <stdexcept>
#include <fstream>
#include <vector>
#include <memory>
#include <fstream>
#include <string>
#include "layer.hpp"
#include "parametricLayer.hpp"
#include "activation_layers.hpp"


template <typename ntype>
class Sequential : public Layer<ntype> {
private:
    std::vector<std::unique_ptr<Layer<ntype>>> layers;   // i layer, creati con new
    Layer<ntype>* create_layer(std::istream& is, const std::string& type,
                               const std::string& msg) {
        if (type == "DenseLayer")   return DenseLayer<ntype>::create_from_stream(is);
        if (type == "SigmoidLayer") return SigmoidLayer<ntype>::create_from_stream(is);
        if (type == "TanhLayer")    return TanhLayer<ntype>::create_from_stream(is);
        throw std::runtime_error(msg + ": tipo di layer sconosciuto: '" + type + "'");
    }

public:
    Sequential() = default;
    ~Sequential() = default;
    Sequential(const Sequential&) = delete;              // copia vietata

    void clear() { layers.clear(); }
    size_t size() const { return layers.size(); }
    std::string get_type() const override { return "Sequential"; }

    
    Sequential& operator=(const Sequential&) = delete;   // assegnamento vietato

    void add(std::unique_ptr<Layer<ntype>> layer) {
        if (!layer) {
            throw std::invalid_argument("[Sequential] il layer da aggiungere e' nullo");
        }
        layers.push_back(std::move(layer));
    }

    // l'uscita di ogni layer e' l'ingresso del successivo, senza copie
    Matrix<ntype>& forward(const Matrix<ntype>& input) override {
        if (layers.size() == 0)
            throw std::runtime_error("[Sequential] la rete non ha layer");
        const Matrix<ntype>* ingresso = &input;   // l'ingresso del prossimo layer
        Matrix<ntype>* uscita = nullptr;          // l'uscita dell'ultimo layer
        for (auto& l : layers) {
            uscita = &l->forward(*ingresso);
            ingresso = uscita;
    }
        return *uscita;
    }


    // salvataggio (Laboratorio 11): per ogni layer il nome, la configurazione e i pesi
    void save_model(const std::string& filename) const {
        std::ofstream os(filename);
        if (!os.is_open())
            throw std::runtime_error("[Sequential] impossibile aprire '" + filename +
                "'. Attenzione: il percorso e' relativo alla cartella da cui si lancia "
                "l'eseguibile, non a quella del sorgente.");
        // Task 3, da completare: 17 cifre significative (Lezione 11); per ogni layer il
        // nome, dato da get_type, e un a capo, poi save_config e save_weights; alla fine
        // su std::cout "[Sequential] modello salvato in '", il nome del file, "'" e un a capo
        os << std::setprecision(17);

        for (int i = 0; i < layers.size(); i++){
            os << layers[i]->get_type() << "\n";
            layers[i]->save_config(os);
            layers[i]->save_weights(os);
        }
    }


    // caricamento: la rete si ricostruisce da sola, layer per layer
    void load_model(const std::string& filename) {
        std::ifstream is(filename);

        if (!is.is_open())
            throw std::runtime_error("[Sequential] impossibile aprire '" + filename +
                "'. Attenzione: il percorso e' relativo alla cartella da cui si lancia "
                "l'eseguibile, non a quella del sorgente.");
        clear();   // via un eventuale modello precedente      


        std::string type;

        // ciclo sui vari nomi di Layer
        while (is >> type) {

            // Il terzo argomento di create_layer è soltanto un messaggio d'errore, non è nulla di assurdo
            std::unique_ptr<Layer<ntype>> l(create_layer(is, type, "[load_model] " + filename));   // subito in un unique_ptr
            
            if (!is)
                throw std::runtime_error("[load_model] " + filename +
                    ": configurazione del layer " + type + " mancante o illeggibile");
            
            // prova a copiare i pesi dal file
            l->load_weights(is);

            if (!is)
                throw std::runtime_error("[load_model] " + filename +
                    ": pesi del layer " + type + " mancanti o non numerici");

            // se tutto va bene trasferisce la proprietà dell'uniqueptr
            add(std::move(l));
        }

        // mai chiamato
        if (!is.eof())   // rete di sicurezza: con i due controlli sopra non scatta
            throw std::runtime_error("[load_model] " + filename + ": file corrotto");
        std::cout << "[Sequential] modello caricato da '" << filename << "'\n";
    }

    // per guardare dentro la rete senza prenderne i layer
    const std::vector<std::unique_ptr<Layer<ntype>>>& get_layers() const { return layers; }
    // at(): un indice sbagliato lancia std::out_of_range (Lezione 18)
    Layer<ntype>* get_layer(int i) const { return layers.at(i).get(); }


};

#endif
