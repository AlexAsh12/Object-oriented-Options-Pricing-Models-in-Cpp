# C++ for Finance – Projet 2026

Projet du cours **C++ for Finance** (ESILV A4) : une petite bibliothèque de pricing d'options
en C++17, avec trois méthodes de valorisation :

- **Black-Scholes** en formule fermée (prix et delta)
- **Cox-Ross-Rubinstein (CRR)**, l'arbre binomial
- **Monte Carlo** sous Black-Scholes (options européennes et asiatiques)

> Rendu : **22 décembre 2026, 11h00**, par e-mail au chargé de TD (zip contenant uniquement des `.cpp` et `.h`, 1 Mo max).

---

## Organisation du code

### Part I – Modèle de Black-Scholes

| Fichier | Rôle |
|---|---|
| `Option.h / .cpp` | Classe abstraite `Option` : maturité `_expiry`, `payoff()` virtuelle pure, `payoffPath()`, `isAsianOption()`, `isAmericanOption()` |
| `EuropeanVanillaOption.h / .cpp` | Option européenne abstraite avec strike, `optionType` (`call` / `put`) |
| `CallOption.h / .cpp`, `PutOption.h / .cpp` | Payoffs `max(S−K, 0)` et `max(K−S, 0)` |
| `BlackScholesPricer.h / .cpp` | Prix (`operator()`) et `delta()` par la formule de Black-Scholes, pour les options vanilles et digitales (deux constructeurs) |

### Part II – Modèle de Cox-Ross-Rubinstein

| Fichier | Rôle |
|---|---|
| `BinaryTree.h` | Template `BinaryTree<T>` : arbre recombinant stocké dans un `vector<vector<T>>` (`setDepth`, `setNode`, `getNode`, `display`) |
| `CRRPricer.h` | Pricer CRR : vérification de l'absence d'arbitrage (D < R < U), refus des options asiatiques, induction arrière (`compute()`), `get(n, i)`, `operator()(bool closed_form = false)` pour la formule fermée. **Bonus** : `priceWithVector()` (privée, la consigne interdit les membres publics en plus), même calcul avec un seul vecteur (mémoire O(N)) |
| `EuropeanDigitalOption.h/.cpp`, `EuropeanDigitalCallOption.h/.cpp`, `EuropeanDigitalPutOption.h/.cpp` | **Options digitales**, sur le modèle de `EuropeanVanillaOption` ; pricées par `CRRPricer` et `BlackScholesPricer` |
| `CRR_Pricer.cpp` | Fonctions de test (CRR, digitales, Black-Scholes digital), appelées depuis `test_main.cpp` |

Formules utilisées :

- Cours au nœud : `S(n, i) = S0 (1+U)^i (1+D)^(n−i)`
- Probabilité risque-neutre : `q = (R − D) / (U − D)`
- Induction arrière : `H(n, i) = [ q H(n+1, i+1) + (1−q) H(n+1, i) ] / (1+R)`, avec `H(N, i) = h(S(N, i))`

### Part III – Options path-dependent et Monte Carlo

| Fichier | Rôle |
|---|---|
| `MT.h / .cpp` | Singleton du générateur Mersenne-Twister (`rand_unif()`, `rand_norm()`) |
| `AsianOption.h / .cpp` | Option asiatique : payoff sur la moyenne du chemin |
| `AsianCallOption.h / .cpp`, `AsianPutOption.h / .cpp` | Call et put asiatiques |
| `BlackScholesMCPricer.h / .cpp` | Pricer Monte Carlo : `generate(n)`, estimation, intervalle de confiance à 95 % |

### Part IV – Retour au CRR

| Fichier | Rôle |
|---|---|
| `AmericanOption.h / .cpp` | Option américaine abstraite avec strike, `isAmericanOption()` renvoie `true` |
| `AmericanCallOption.h / .cpp`, `AmericanPutOption.h / .cpp` | Call et put américains |
| `CRRPricer.h` | Exercice anticipé : `H(n, i) = max(continuation, h(S(n, i)))`, politique d'exercice dans un `BinaryTree<bool>` lue par `getExercise(n, i)`, constructeur `CRRPricer(option, depth, S0, r, sigma)` pour approximer Black-Scholes |

---

## Compiler et lancer

Avec CMake :

```bash
cmake -S . -B build
cmake --build build
./build/CppFinanceProject
```

Ou directement avec g++ (compile tous les fichiers, `main` dans `test_main.cpp`) :

```bash
g++ -std=c++17 -Wall *.cpp -o tests
./tests
```

---

## Règles du sujet à respecter avant le rendu

- **Aucun `main()`** dans le zip rendu : les fichiers de test (`test_main.cpp`, `CRR_Pricer.cpp`) sont à retirer, le correcteur utilise son propre `main`.
- Ne mettre dans le zip que les `.h` et `.cpp` (pas `CMakeLists.txt`, `README.md`, ni le dossier `docs/`).
- **Pas de membre public en plus** de ceux demandés par le sujet.
- Noms de classes et signatures **exactement** comme dans l'énoncé (`EuropeanVanillaOption`, `CRRPricer`, …).
- Nom du zip : les noms de famille de **tous** les membres par ordre alphabétique (ex. `DUPONT_MARTIN_ROBERT.zip`, consigne du prof qui remplace celle de l'énoncé) ; objet du mail : `C++ for Finance project 2026`.

## Préparer la mini-soutenance

- [`docs/Guide_revision_soutenance.md`](docs/Guide_revision_soutenance.md) : réponses aux 45 questions de la banque, avec des exemples tirés de notre code
- `docs/Banque de questions – Mini-soutenance C++ Finance.pdf` : la banque de questions du prof

## Workflow Git

- Une branche par partie (`partie-3`, `CRR-Pricer_Alex`, …)
- Pull request vers `main` une fois la partie relue
- Ne pas committer les exécutables (`*.exe`, déjà dans le `.gitignore`)
