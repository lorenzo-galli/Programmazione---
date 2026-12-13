<div align="center">

# 🧠 BASIC_NEURAL++

**Una rete neurale MLP scritta da zero in C++17, per riconoscere le cifre scritte a mano di MNIST**

![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C?logo=cplusplus&logoColor=white)
![CMake](https://img.shields.io/badge/build-CMake%203.15%2B-064F8C?logo=cmake&logoColor=white)
![Eigen](https://img.shields.io/badge/algebra%20lineare-Eigen%203-8A2BE2)
![OpenCV](https://img.shields.io/badge/immagini-OpenCV-5C3EE8?logo=opencv&logoColor=white)
![Stato](https://img.shields.io/badge/stato-Laboratorio%2012-orange)

*Corso di [Programmazione Scientifica++](https://cristiano-de-michele.netlify.app/prog-sci/), Laurea triennale in Fisica, Sapienza Università di Roma*

</div>

---

## 📑 Indice

1. [Panoramica](#-panoramica)
2. [Struttura del progetto](#-struttura-del-progetto)
3. [Dipendenze tra le classi](#-dipendenze-tra-le-classi)
4. [Il cuore: `Layer`, `Sequential` e il forward](#-il-cuore-layer-sequential-e-il-forward)
5. [Template: float o double](#-template-float-o-double)
6. [`std::unique_ptr` e proprietà della memoria](#-stdunique_ptr-e-proprietà-della-memoria)
7. [Input / Output](#-input--output)
8. [Dataset MNIST e normalizzazione](#-dataset-mnist-e-normalizzazione)
9. [Design pattern usati](#-design-pattern-usati)
10. [Gestione degli errori](#-gestione-degli-errori)
11. [Compilare ed eseguire](#-compilare-ed-eseguire)
12. [Esempio d'uso](#-esempio-duso)
13. [Roadmap](#-roadmap)
14. [Crediti](#-crediti)

---

## 🔭 Panoramica

Il framework è **header-only** (tutto in file `.hpp`, tranne `main.cpp`) e costruito per strati lungo i laboratori del corso. Lo stato attuale è quello al termine del **Laboratorio 12**:

| Funzionalità | Stato | Dove |
|---|:---:|---|
| Layer densi e attivazioni (sigmoide, tanh) | ✅ | `parametricLayer.hpp`, `activation_layers.hpp` |
| Rete `Sequential` con forward | ✅ | `sequential.hpp` |
| Template su `float` / `double` | ✅ | tutti gli header |
| Salvataggio e caricamento del modello | ✅ | `sequential.hpp`, `layer.hpp` |
| Dataset MNIST da CSV, batch, shuffle, z-score | ✅ | `mnist_dataset.hpp`, `dataset.hpp` |
| Augmentation delle immagini (OpenCV) | ✅ | `mnist_dataset.hpp`, `opencv_wrap.hpp` |
| Loss, Optimizer, Scheduler (interfacce pronte) | ✅ | `loss.hpp`, `optimizers.hpp`, `schedulers.hpp` |
| Backpropagation | ⏳ | Laboratorio 13 |
| Trainer e metriche | ⏳ | Laboratorio 14 |

La rete di esempio è un MLP $784 \to 128 \to 10$ con attivazioni sigmoidi: ogni immagine $28 \times 28$ diventa un vettore di $784$ ingressi, e le $10$ uscite corrispondono alle cifre da $0$ a $9$.

---

## 📁 Struttura del progetto

```text
.
├── CMakeLists.txt          # build: C++17, -O3 -Wall, Eigen e OpenCV
├── main.cpp                # le prove dei Task 2-7 del Laboratorio 12
│
├── eigen_wrap.hpp          # alias Matrix<ntype> sopra Eigen
├── randnumgen.hpp          # generatore casuale (Singleton), oggetto globale `rng`
│
├── layer.hpp               # Layer<ntype>: classe base astratta + enum di inizializzazione
├── parametricLayer.hpp     # ParametricLayer<ntype> e DenseLayer<ntype>
├── activation_layers.hpp   # ActivationLayer, SigmoidLayer, TanhLayer
├── sequential.hpp          # Sequential<ntype>: la rete, salva e carica
│
├── dataset.hpp             # Batch<ntype> e BaseDataset<ntype> (interfaccia)
├── mnist_dataset.hpp       # MnistDataset<ntype>: lettura CSV, batch, shuffle
├── opencv_wrap.hpp         # opencv_wrap: mostra, salva e trasforma le immagini
│
├── loss.hpp                # Loss<ntype>, MSELoss<ntype>
├── optimizers.hpp          # Optimizer<ntype>, SDOptimizer<ntype>
└── schedulers.hpp          # Scheduler<ntype>, fixedScheduler<ntype>
```

---

## 🕸️ Dipendenze tra le classi

### Dipendenze tra gli header (`#include`)

```mermaid
flowchart TD
    main([main.cpp])

    subgraph Rete["🧱 La rete"]
        seq[sequential.hpp]
        par[parametricLayer.hpp]
        act[activation_layers.hpp]
        lay[layer.hpp]
    end

    subgraph Dati["📦 I dati"]
        mn[mnist_dataset.hpp]
        ds[dataset.hpp]
        cv[opencv_wrap.hpp]
    end

    subgraph Addestramento["🎯 Addestramento (pronto per il Lab 13)"]
        loss[loss.hpp]
        opt[optimizers.hpp]
        sch[schedulers.hpp]
    end

    eig[eigen_wrap.hpp]
    rnd[randnumgen.hpp]

    main --> seq
    main --> mn
    main --> par
    main --> act
    main --> rnd

    seq --> lay
    seq --> par
    seq --> act
    par --> lay
    par --> rnd
    act --> lay
    lay --> eig

    mn --> ds
    mn --> cv
    mn --> eig
    mn --> rnd
    ds --> eig
    cv --> rnd

    loss --> eig
    opt --> eig
    sch --> opt
```

> 💡 `loss.hpp`, `optimizers.hpp` e `schedulers.hpp` non sono ancora inclusi da `main.cpp`: sono le interfacce che userà il Trainer del Laboratorio 14.

### Gerarchia delle classi

```mermaid
classDiagram
    direction TB

    class Layer~ntype~ {
        <<abstract>>
        #Matrix outputs
        +forward(input) Matrix
        +get_type() string
        +save_config(os)
        +save_weights(os)
        +load_weights(is)
    }
    class ParametricLayer~ntype~ {
        #gauss() ntype
    }
    class DenseLayer~ntype~ {
        +Matrix Wt
        +int Nnodes
        +int Nin
        +forward(input) Matrix
        +create_from_stream(is)$ DenseLayer
    }
    class ActivationLayer~ntype~
    class SigmoidLayer~ntype~ {
        +forward(input) Matrix
        +create_from_stream(is)$ SigmoidLayer
    }
    class TanhLayer~ntype~ {
        +forward(input) Matrix
        +create_from_stream(is)$ TanhLayer
    }
    class Sequential~ntype~ {
        -vector~unique_ptr~Layer~~ layers
        +add(layer)
        +forward(input) Matrix
        +save_model(filename)
        +load_model(filename)
        -create_layer(is, type, msg) Layer
    }

    Layer <|-- ParametricLayer
    ParametricLayer <|-- DenseLayer
    Layer <|-- ActivationLayer
    ActivationLayer <|-- SigmoidLayer
    ActivationLayer <|-- TanhLayer
    Layer <|-- Sequential
    Sequential "1" *-- "0..*" Layer : possiede via unique_ptr
```

`Sequential` **è un** `Layer` (può stare dentro un'altra `Sequential`) e **ha** una sequenza di `Layer`: è il pattern *Composite*.

### Dataset, loss, ottimizzatori

```mermaid
classDiagram
    direction LR

    class BaseDataset~ntype~ {
        <<abstract>>
        #bool z_score
        +reset_and_shuffle(shuffle)
        +has_next_batch() bool
        +get_next_batch() Batch
        +get_num_batches() int
        +get_mean() vector
        +get_std() vector
        +set_z_score(b)
    }
    class MnistDataset~ntype~ {
        -vector ds
        -vector indices
        -opencv_wrap img
        +load_csv(fn, maxelem)
        +augmentation(am, ap, ...)
        +show_elem(t)
        +save_elem(t)
    }
    class Batch~ntype~ {
        <<struct>>
        +Matrix inputs
        +Matrix targets
    }
    class opencv_wrap
    BaseDataset <|-- MnistDataset
    MnistDataset ..> Batch : produce
    MnistDataset *-- opencv_wrap

    class Loss~ntype~ {
        <<abstract>>
        +forward(pred, targ) ntype
        +backward(pred, targ) Matrix
    }
    class MSELoss~ntype~
    Loss <|-- MSELoss

    class Optimizer~ntype~ {
        <<abstract>>
        +step()
        +set_lr(lr)
        +get_lr() ntype
        +update(param, grad)
    }
    class SDOptimizer~ntype~
    Optimizer <|-- SDOptimizer

    class Scheduler~ntype~ {
        <<abstract>>
        #ntype current_lr
        #Optimizer* optimizer
        +step(epoch)
    }
    class fixedScheduler~ntype~
    Scheduler <|-- fixedScheduler
    Scheduler o-- Optimizer : puntatore non posseduto
```

---

## ⚙️ Il cuore: `Layer`, `Sequential` e il forward

### Il layer denso

Ogni `DenseLayer` con $N_n$ neuroni e $N_i$ ingressi calcola

$$
z = W\,x, \qquad W \in \mathbb{R}^{N_n \times N_i}
$$

con $x$ una matrice $N_i \times B$ (una colonna per elemento del batch). Seguono le attivazioni, applicate elemento per elemento:

| Layer | Formula | Codice |
|---|---|---|
| `SigmoidLayer` | $\sigma(z) = \dfrac{1}{1 + e^{-z}}$ | `uno / (uno + (-input.array()).exp())` |
| `TanhLayer` | $\tanh(z)$ | `input.array().tanh()` |

### Inizializzazione dei pesi

`DenseLayer` sceglie la scala $s$ in base a `InitType` e `DistroType`:

| `InitType` | Distribuzione uniforme: pesi in $[-s, +s]$ | Gaussiana: media $0$, deviazione standard $s$ |
|---|---|---|
| `HE` | $s = \sqrt{6 / N_i}$ | $s = \sqrt{2 / N_i}$ |
| `XAVIER` | $s = \sqrt{6 / (N_n + N_i)}$ | $s = \sqrt{2 / (N_n + N_i)}$ |

I numeri gaussiani si ottengono con **Box-Muller** (`ParametricLayer::gauss()`), a partire dal generatore globale `rng`.

### Il forward senza copie

```mermaid
sequenceDiagram
    participant M as main
    participant S as Sequential
    participant D1 as DenseLayer 128x784
    participant A1 as SigmoidLayer
    participant D2 as DenseLayer 10x128
    participant A2 as SigmoidLayer

    M->>S: forward(input)
    S->>D1: forward(input)
    D1-->>S: outputs (riferimento)
    S->>A1: forward(outputs di D1)
    A1-->>S: outputs (riferimento)
    S->>D2: forward(outputs di A1)
    D2-->>S: outputs (riferimento)
    S->>A2: forward(outputs di D2)
    A2-->>S: outputs (riferimento)
    S-->>M: Matrix& (uscita dell'ultimo layer)
```

Ogni layer **tiene la propria uscita** nell'attributo `outputs` e restituisce un *riferimento* ad esso. `Sequential::forward` concatena i layer scorrendo due puntatori (`ingresso` e `uscita`): nessuna matrice viene copiata tra uno strato e l'altro. Conseguenza da ricordare: il riferimento restituito vale fino al forward successivo.

---

## 🧬 Template: float o double

Tutto il framework è parametrizzato sul tipo numerico `ntype`, così si può confrontare `float` e `double` (precisione contro velocità) cambiando una sola riga in `main.cpp`.

| Elemento | Dichiarazione | Note |
|---|---|---|
| Alias di matrice | `template <typename ntype> using Matrix = Eigen::Matrix<ntype, Dynamic, Dynamic>;` | un *alias template*: `Matrix<float>`, `Matrix<double>`, `Matrix<int>` |
| Classi | `template <typename ntype> class Layer`, `DenseLayer`, `Sequential`, `MnistDataset`, `Loss`, `Optimizer`... | ogni classe è un template |
| Struct | `template <typename ntype> struct Batch` | gli ingressi e i bersagli hanno lo stesso tipo della rete |
| Factory | `static DenseLayer<ntype>* create_from_stream(std::istream&)` | funzione statica di un template |
| Generatore casuale | `template <class ntype, class engine> class randnumgen` | due parametri: tipo e motore (qui `double` e `std::mt19937_64`) |

**Perché tutto in `.hpp`?** Il compilatore genera il codice di un template solo quando lo istanzia (ad esempio con `DenseLayer<float>`), e per farlo deve vederne l'intera definizione: per questo l'implementazione non può stare in un `.cpp` separato.

**Perché `using bc::outputs;`?** In una classe derivata da un template, i membri della classe base *dipendente* non vengono trovati dal nome semplice. Le righe `using bc = ActivationLayer<ntype>; using bc::outputs;` li rendono visibili senza scrivere ogni volta `this->outputs`.

```cpp
// Cambiare precisione = cambiare un solo tipo
Sequential<float>  rete_veloce;
Sequential<double> rete_precisa;
```

> 📌 Gli elementi del dataset sono sempre `mnist_dataset_elem<int>` (pixel interi da 0 a 255): la conversione a `ntype` avviene solo in `get_next_batch()`.

---

## 🧷 `std::unique_ptr` e proprietà della memoria

Regola del progetto: **un solo proprietario per ogni oggetto**. `Sequential` possiede i suoi layer, e quando viene distrutta ogni `unique_ptr` distrugge il proprio layer: niente `delete` a mano, niente perdite di memoria.

```mermaid
flowchart LR
    main["main<br/>make_unique&lt;DenseLayer&gt;"] -- "std::move" --> add["Sequential::add"]
    add -- "push_back(std::move)" --> vec[("vector&lt;unique_ptr&lt;Layer&gt;&gt;<br/>layers")]
    vec -- "distruttore" --> del["ogni layer viene distrutto"]
```

| Dove | Cosa | Perché |
|---|---|---|
| `Sequential::layers` | `std::vector<std::unique_ptr<Layer<ntype>>>` | la rete **possiede** i layer; il puntatore a `Layer` abilita il polimorfismo |
| `Sequential::add` | prende `std::unique_ptr<Layer<ntype>>` **per valore** e fa `std::move` | il layer viene *ceduto* alla rete; il chiamante non lo possiede più |
| `main.cpp` | `rete.add(std::make_unique<DenseLayer<float>>(...))` | un `make_unique` produce un temporaneo, quindi non serve nemmeno scrivere `std::move` |
| `Sequential::forward` | `for (auto& l : layers)` | un `unique_ptr` **non è copiabile**: si scorre per riferimento |
| `Sequential::load_model` | `std::unique_ptr<Layer<ntype>> l(create_layer(...));` | il puntatore grezzo della factory finisce **subito** in uno `unique_ptr`: se subito dopo scatta un'eccezione, il layer non viene perso |
| `Sequential::clear` | `layers.clear()` | ogni `unique_ptr` distrugge il suo layer |
| `get_layers()` | restituisce `const std::vector<...>&` | si può guardare dentro la rete senza prendere la proprietà dei layer |
| `get_layer(i)` | restituisce `Layer*` da `.get()` | puntatore **non posseduto**; `at(i)` lancia `std::out_of_range` per un indice sbagliato |
| `Scheduler::optimizer` | `Optimizer<ntype>*` grezzo | non lo possiede: lo crea e lo distrugge il `main` |

> Regola pratica: `unique_ptr` per **possedere**, puntatore grezzo o riferimento per **usare senza possedere**.

---

## 💾 Input / Output

### Panoramica dei flussi

```mermaid
flowchart LR
    csv[("mnist_train.csv")] -- "load_csv" --> ds["MnistDataset"]
    ds -- "get_next_batch" --> batch["Batch&lt;ntype&gt;"]
    batch -- "forward" --> rete["Sequential"]
    rete -- "save_model" --> txt[("modello.txt")]
    txt -- "load_model" --> rete
    ds -- "show_elem / save_elem" --> img["finestra OpenCV / mnist-t.png"]
```

### Tabella delle funzioni di I/O

| Funzione | Classe | Direzione | Cosa fa |
|---|---|:---:|---|
| `load_csv(fn, maxelem)` | `MnistDataset` | 📥 | legge il CSV con `std::ifstream`, `getline` e `stringstream`; salta l'intestazione |
| `save_model(filename)` | `Sequential` | 📤 | scrive nome, configurazione e pesi di ogni layer |
| `load_model(filename)` | `Sequential` | 📥 | ricostruisce la rete layer per layer con il Factory Method |
| `save_config(os)` | `Layer` e derivate | 📤 | scrive gli argomenti del costruttore |
| `save_weights(os)` / `load_weights(is)` | `Layer` e derivate | 📤 / 📥 | scrive e legge i pesi, uno per riga |
| `create_from_stream(is)` | `DenseLayer`, `SigmoidLayer`, `TanhLayer` | 📥 | factory statica: legge la configurazione e crea il layer |
| `show_elem(t)` / `show(...)` | `MnistDataset` | 🖼️ | mostra la cifra in una finestra (ESC o chiusura per uscire) |
| `save_elem(t)` | `MnistDataset` | 📤 | scrive `mnist-t.png` nella cartella di lancio |
| `load_from_file(fn)` | `opencv_wrap` | 📥 | carica un'immagine, la porta a $28\times 28$ e la centra come MNIST |

### Formato del file CSV (input)

```text
label,1x1,1x2,...,28x28      ← intestazione, viene saltata
5,0,0,0,...,253,18,0         ← etichetta, poi 784 pixel (0-255), riga dopo riga
0,0,0,0,...                   ← un elemento per riga
```

### Formato del file del modello (output di `save_model`)

Per ogni layer: il **nome**, la **configurazione**, i **pesi**. Per la rete $784 \to 128 \to 10$:

```text
DenseLayer
128 784            ← Nnodes e Nin: gli argomenti del costruttore
0.0123456789...    ← i 128 × 784 pesi, uno per riga
...
SigmoidLayer       ← nessun argomento, nessun peso
                   ← (riga vuota)
DenseLayer
10 128
...
SigmoidLayer
```

Tre dettagli che contano:

- `os.precision(17)`: con 17 cifre significative un `double` (e quindi anche un `float`) si rilegge **identico**.
- Il percorso del file è relativo alla cartella **da cui si lancia l'eseguibile**, non a quella del sorgente.
- Nel caricamento si controlla lo stato dello stream dopo la configurazione e dopo i pesi: un file troncato o con testo al posto dei numeri lancia un'eccezione con un messaggio chiaro.

### Come funziona `load_model`

```mermaid
flowchart TD
    A([load_model]) --> B["apri il file<br/>(errore se non si apre)"]
    B --> C["clear(): via il modello precedente"]
    C --> D{"leggi il nome<br/>del layer"}
    D -- "fine file" --> Z([modello caricato])
    D -- "nome letto" --> E["create_layer: Factory Method<br/>DenseLayer, SigmoidLayer, TanhLayer"]
    E -- "nome sconosciuto" --> X["runtime_error"]
    E --> F["avvolgi nello unique_ptr"]
    F --> G["load_weights"]
    G --> H["add(std::move(l))"]
    H --> D
```

---

## 🖼️ Dataset MNIST e normalizzazione

### Dalla riga del CSV al batch

```mermaid
flowchart LR
    r["riga CSV"] --> e["mnist_dataset_elem&lt;int&gt;<br/>pixels 784×1 + val"]
    e --> v["ds: vector di elementi"]
    v --> idx["indices: ordine di visita"]
    idx --> g["get_next_batch"]
    g --> aug{"augmentation?"}
    aug -- "no" --> n
    aug -- "sì (copia modificata)" --> n["normalizzazione"]
    n --> b["Batch: inputs 784×1, targets 10×1"]
```

### Le due normalizzazioni

Con $x \in [0, 255]$ il valore di un pixel:

| Modalità | Formula | Uso |
|---|---|---|
| **Predefinita** (libro di Rashid) | $x' = 0.01 + 0.99 \cdot \dfrac{x}{255}$ | ingressi in $[0.01,\ 1]$, adatti alla sigmoide |
| **Z-score** (`set_z_score(true)`) | $x' = \dfrac{x/255 - \mu}{\sigma}$, con $\mu = 0.1307$ e $\sigma = 0.3081$ | ingressi a media $0$ e varianza $1$ |

### I bersagli

Per un'etichetta $c \in \{0, \dots, 9\}$ il vettore dei bersagli ha $10$ componenti:

| Modalità | Componente $c$ | Le altre $9$ |
|---|:---:|:---:|
| Predefinita (uscita sigmoide) | $0.99$ | $0.01$ |
| `set_targ_pm_one(true)` (uscita tanh) | $0.99$ | $-0.99$ |

I valori $0.01$ e $0.99$ (invece di $0$ e $1$) evitano che la sigmoide debba arrivare a saturazione.

### Un'epoca

```cpp
train.reset_and_shuffle();              // indici da capo, mescolati (Fisher-Yates)
while (train.has_next_batch()) {
    Batch<float> b = train.get_next_batch();   // un elemento per batch
    Matrix<float>& y = rete.forward(b.inputs);
}
```

Lo shuffle **non sposta i dati**: mescola solo il vettore `indices`, che dice in che ordine visitare `ds`. Il generatore è `rng`, quindi `rng.seed(42)` rende l'ordine riproducibile.

### Augmentation (codice fornito)

| `aug_mode` | Comportamento | Batch per epoca |
|:---:|---|:---:|
| `0` | nessuna augmentation | $N$ |
| `1` | rotazione, traslazione e scala casuali con probabilità `aug_prob` | $N$ |
| `2` | ogni elemento tre volte: originale, ruotato di $+\alpha$ e di $-\alpha$ | $3N$ |
| `3` | ogni elemento due volte: originale e trasformato a caso | $2N$ |

L'augmentation lavora su una **copia** dell'elemento: il dataset originale non viene mai modificato.

---

## 🏛️ Design pattern usati

| Pattern | Dove | Idea |
|---|---|---|
| **Composite** | `Sequential` è un `Layer` e contiene `Layer` | una rete si usa come un layer qualsiasi, anche annidata |
| **Factory Method** | `create_from_stream` e `Sequential::create_layer` | dal nome letto nel file si crea il layer giusto |
| **Singleton** | `randnumgen::get()` e l'alias globale `rng` | un solo generatore in tutto il programma, copia e assegnamento con `= delete` |
| **Strategy** | `Loss`, `Optimizer`, `Scheduler` | l'algoritmo si sostituisce senza toccare chi lo usa |
| **Template Method / interfaccia** | `BaseDataset` | chi addestra usa solo `reset_and_shuffle`, `has_next_batch`, `get_next_batch` |
| **RAII** | `unique_ptr`, `std::ifstream`, `std::ofstream` | le risorse si liberano da sole, anche in caso di eccezione |

---

## 🚨 Gestione degli errori

Il framework segnala gli errori con **eccezioni** (`<stdexcept>`), tutte catturate nel `main`:

| Dove | Eccezione | Quando |
|---|---|---|
| `DenseLayer::forward` | `std::runtime_error` | le righe dell'ingresso non coincidono con $N_i$ |
| `Sequential::add` | `std::invalid_argument` | il layer da aggiungere è nullo |
| `Sequential::forward` | `std::runtime_error` | la rete non ha layer |
| `Sequential::get_layer` | `std::out_of_range` | indice sbagliato (da `at()`) |
| `Sequential::create_layer` | `std::runtime_error` | tipo di layer sconosciuto nel file |
| `Sequential::save_model`, `load_model` | `std::runtime_error` | file non apribile, configurazione o pesi mancanti, file corrotto |
| `MnistDataset::load_csv` | `std::runtime_error` | file non apribile, etichetta o pixel non numerici, troppi pixel, file vuoto (con numero di riga e di colonna) |
| `MnistDataset::getelem` | `std::out_of_range` | indice sbagliato |
| `opencv_wrap::load_from_file`, `save_image` | `std::runtime_error` | immagine non trovata o non scrivibile |

```cpp
int main() {
    try {
        // ...
    } catch (const std::exception& e) {
        std::cerr << "Errore: " << e.what() << "\n";
        return 1;
    }
}
```

---

## 🛠️ Compilare ed eseguire

### Requisiti

| Strumento | Versione |
|---|---|
| Compilatore C++ | `g++` o `clang++` con C++17 |
| CMake | 3.15 o superiore |
| Eigen | 3 (se manca, si usa la copia in `libs/eigen`) |
| OpenCV | 4 o 5 |

```bash
# Ubuntu / Debian
sudo apt install g++ cmake libeigen3-dev libopencv-dev

# macOS
brew install cmake eigen opencv
```

### Dataset

Scarica [`mnist_csv.zip`](https://cristiano-de-michele.netlify.app/prog-sci/dati/mnist_csv.zip) (14 MB) ed estrai `mnist_train.csv` (60 000 immagini) e `mnist_test.csv` (10 000) **nella cartella da cui lanci l'eseguibile**.

### Build

```bash
cmake -B build
cmake --build build
./build/basic_neural      # lancialo dalla cartella che contiene mnist_train.csv
```

Per cercare errori di memoria, nel `CMakeLists.txt` si possono attivare le righe commentate di **AddressSanitizer** (`-fsanitize=address -g`).

---

## 🚀 Esempio d'uso

```cpp
#include <memory>
#include "randnumgen.hpp"
#include "sequential.hpp"
#include "mnist_dataset.hpp"

int main() {
    rng.seed(42);                                         // risultati riproducibili

    MnistDataset<float> train("mnist_train.csv", 1000);   // le prime 1000 righe

    // MLP 784 -> 128 -> 10
    Sequential<float> rete;
    rete.add(std::make_unique<DenseLayer<float>>(128, 784, InitType::XAVIER, DistroType::GAUSSIAN));
    rete.add(std::make_unique<SigmoidLayer<float>>());
    rete.add(std::make_unique<DenseLayer<float>>(10, 128, InitType::XAVIER, DistroType::GAUSSIAN));
    rete.add(std::make_unique<SigmoidLayer<float>>());

    train.reset_and_shuffle();
    Batch<float> b = train.get_next_batch();
    Matrix<float>& y = rete.forward(b.inputs);            // 10 x 1

    std::cout << "uscita:    " << y.transpose() << "\n"
              << "bersaglio: " << b.targets.transpose() << std::endl;

    rete.save_model("modello.txt");                       // salva
    Sequential<float> copia;
    copia.load_model("modello.txt");                      // ricarica
}
```

---

## 🙏 Crediti

- Corso **Programmazione Scientifica++**, prof. Cristiano De Michele, Sapienza Università di Roma: [sito del corso](https://cristiano-de-michele.netlify.app/prog-sci/)
- Metodologia ispirata al libro *Make Your Own Neural Network* di Tariq Rashid
- Codice fornito dal corso: `opencv_wrap.hpp`, `randnumgen.hpp` e le funzioni di augmentation
- Dataset: [MNIST](http://yann.lecun.com/exdb/mnist/), in formato CSV
- README fatto da Claude ⎨