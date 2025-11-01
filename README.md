

# FinancialPortfolio

Acest proiect demonstrează conceptele de: încapsulare, inițializarea membrilor în constructor, eliberarea memoriei pe heap în destructor, copy constructor (deep copy) și move constructor. Structura respectă specificațiile proiectului; build-ul se realizează cu CMake în `build/`.

## Cum se construiește și rulează

Deschide un terminal în directorul proiectului și rulează una din opțiunile de mai jos, în funcție de ce demo vrei să vezi.

1) Run implicit (DEEP COPY - comportamentul implicit)

```bash
# build separat (safe)
mkdir -p build
cd build
cmake ..
make
./FinancialPortfolio
```

Aceasta construiește proiectul cu configurația implicită (deep copy în `Portfolio`) și rulează executabilul din `build/`.

2) Run SHALLOW-COPY demo (DEMONSTRAȚIE — ATENȚIE: poate provoca crash)

```bash
# folosim un build separat pentru a nu rescrie cache-ul curent
mkdir -p build_bad
cd build_bad
cmake -DDEMO_BAD_COPY=ON ..
make
./FinancialPortfolio
```

Această comandă activează `DEMO_BAD_COPY` (flag CMake) care compilează și rulează `PortfolioShallow` — o demonstrație intenționat greșită de shallow copy care poate duce la double-delete/undefined behaviour (posibil crash). Rulează această demonstrație doar pentru investigații și testare; pentru diagnosticare memorie folosește `valgrind`.

## Specificații implementate (mapping 1–6)

1) Build cu CMake (3p)
- Ce face: `CMakeLists.txt` (root) setează C++17, include `include/` și compilează sursele din `src/`.
- Unde: `CMakeLists.txt` (rădăcina proiectului).
- Cum verifici: din root:

```bash
mkdir -p build
cd build
cmake ..
make
./FinancialPortfolio
```

- Scop: asigură un build portabil și reproductibil; execuți binarul generat pentru a vedea mesajele din constructori/destructori.

2) Încapsulare (1p)
- Ce face: clasele ascund starea internă și expun metode publice pentru acces.
- Unde: `include/Stock.h` (`symbol`, `price` private) și `include/Portfolio.h` (`Stock** stocks`, `size` private).
- Scop: protejează invarianta internă și previne modificări neautorizate; verifici folosind metodele publice din `main.cpp` sau citind header-ele.

3) Inițializarea membrilor în constructor (1p)
- Ce face: membrii sunt inițializați în lista de inițializare (ex. `Stock::Stock(...): symbol(symbol), price(price)`) și `Portfolio()` setează `stocks(nullptr), size(0)`.
- Unde: `src/Stock.cpp`, `src/Portfolio.cpp`.
- Scop: garantează construirea corectă a membrilor și evită membri neinițializați.

4) Eliberarea heap-ului în destructor (1p)
- Ce face: `Portfolio::~Portfolio()` eliberează fiecare `Stock*` și `delete[] stocks`.
- Unde: `src/Portfolio.cpp`, `src/Stock.cpp`.
- Scop: previne memory leaks; se verifică prin rulare sau folosind un instrument de analiză a memoriei (ex: valgrind).

5) Suprascrierea copy constructor-ului (2p)
- Ce face: `Portfolio::Portfolio(const Portfolio& other)` implementează deep copy (se alocă un nou array și se clonează fiecare `Stock`).
- Unde: `src/Portfolio.cpp`, `src/Stock.cpp`.
- Scop: evită double-delete care ar apărea cu copy implicit (shallow). Demo în `main.cpp` folosește `Portfolio p2 = p1;` pentru a arăta apelurile la copy.

6) Crearea unui move constructor (2p)
- Ce face: `Portfolio::Portfolio(Portfolio&& other) noexcept` transferă ownership-ul (`stocks`, `size`) din `other` în `this` și lasă `other` într-o stare validă.
- Unde: `src/Portfolio.cpp`, `src/Stock.cpp`.
- Scop: permite transfer eficient de resurse (fără deep copy), util pentru return-by-value și operații pe containere.

Cum se verifică concret (scurt): în `src/main.cpp` apar liniile

```cpp
Portfolio p1;
// adăugare acțiuni
Portfolio p2 = p1;            // copy
Portfolio p3 = std::move(p1); // move
```

Rulând programul vei vedea mesajele din copy/move/destructor care demonstrează comportamentul.

### Demo suplimentar: ilustrare a copy-ului superficial (shallow) — opțional

Există o implementare separată, `PortfolioShallow`, destinată exclusiv ilustrației: arată consecințele unui copy constructor superficial (shallow copy). Implementarea principală `Portfolio` rămâne deep copy (corectă); `PortfolioShallow` este folosită doar pentru demonstrație.

- Fișiere: `include/PortfolioShallow.h`, `src/PortfolioShallow.cpp`
- Comportament: copy constructorul pentru `PortfolioShallow` copiază pointerii (`stocks = other.stocks;`), rezultând două obiecte care dețin aceleași pointere. La distrugere, ambele vor apela `delete` pe aceleași adrese — double-delete / comportament indefinit (posibil crash).

Această demonstrație nu este activă în mod implicit. Pentru a o activa (atenție: poate cauza crash), recompilează cu flag-ul CMake `DEMO_BAD_COPY`:

```bash
mkdir build
cd build
cmake -DDEMO_BAD_COPY=ON ..
make
./FinancialPortfolio
```

Mesajele programului vor indica clar momentul în care are loc copierea superficială și, la terminare, se pot observa erori de deallocare sau un comportament necoerent (segfault).

## Fișiere cheie și ce să căutați acolo
- `include/Stock.h` / `src/Stock.cpp` — constructor, destructor, copy & move constructors, get/set.
- `include/Portfolio.h` / `src/Portfolio.cpp` — memorie dinamică (`Stock**`), addStock (alocă pe heap), destructor (eliberare heap), copy ctor (deep copy) și move ctor (transferă ownership).
- `include/MarketSimulator.h` / `src/MarketSimulator.cpp` — modifică prețurile (arată efectele asupra obiectelor din portofoliu).
- `src/main.cpp` — scenariu complet care adaugă acțiuni, copiază portofolii, mută și simulează piața; toate părțile semnificative afișează mesaje în consolă.

## Ce să urmărești în output când rulezi programul
- Mesaje precum `[Stock] Constructor: AAPL @ 150` la crearea acțiunilor.
- Mesaje `[Stock] Copy constructor` când se creează copii ale `Stock`-urilor în timpul `Portfolio` copy.
- Mesaje `[Portfolio] Copy constructor` și `[Portfolio] Move constructor` la operațiile respective.
- La final, destructori `[Stock] Destructor: ...` și `[Portfolio] Destructor (freeing stocks)` confirmă eliberarea memoriei.

## Observații și recomandări

- Pentru claritate didactică am folosit pointeri nativi (`new`/`delete`) pentru a evidenția responsabilitatea manuală asupra memoriei, evitând mecanismele STL care ar ascunde aceste detalii.
- Pot adăuga un comentariu în `include/Portfolio.h` care explică explicit ownership-ul și riscul double-delete în absența unui deep-copy.
- Pot adăuga un `.gitignore` care exclude `build/` și directoarele auxiliare înainte de a publica repository-ul.

Dacă doriți, pot aplica aceste modificări minore (`include`-uri de comentarii, `.gitignore`) sau pot oferi o scurtă interpretare a output-ului la rulare. Spuneți-mi ce preferați.
