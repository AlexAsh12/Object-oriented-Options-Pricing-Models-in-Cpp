# Guide de révision – mini-soutenance C++ Finance

Mini-soutenance individuelle : 3 minutes, 3 questions notées sur 2 points chacune (connaissances C++, conception orientée objet, raisonnement algorithmique). Note finale plafonnée à 12/20 en dessous de 2/6 à la soutenance.

## Mode d'emploi

Chaque question de la banque (`docs/Banque de questions – Mini-soutenance C++ Finance.pdf`) a une réponse en 2 à 4 phrases, puis un exemple tiré de notre code. En soutenance, donne d'abord l'idée en une phrase, puis l'exemple : 3 minutes pour 3 questions, soit environ 1 minute par réponse.

Les exemples renvoient au code de la branche `main` après la fusion des parties I à IV (classes d'options découpées en fichiers `Option.h`, `EuropeanVanillaOption.h`, `CallOption.h`…, options digitales dans `EuropeanDigitalOption.h`…, options américaines dans `AmericanOption.h`…).

## A. Fondamentaux du C++

**A01. Passage par valeur ou par référence ?** Par valeur, la fonction reçoit une copie : la modifier ne change pas l'original, et copier un gros objet coûte du temps. Par référence, la fonction travaille directement sur l'objet de l'appelant, sans copie. Dans le projet : `payoff(double S)` reçoit un `double` par valeur, ce qui est normal pour un petit type. `payoffPath(std::vector<double> path)` copie le vecteur à chaque appel, car l'énoncé impose cette signature.

**A02. Intérêt du passage par `const&` ?** On évite la copie, comme avec une référence, et le compilateur garantit qu'on ne modifie pas l'objet. C'est le bon choix pour lire un objet lourd (vector, string, objet). Dans le projet : `BinaryTree::toString(const T& value)` et `catch (const std::exception& e)` dans `CRR_Pricer.cpp`.

**A03. Pointeur ou référence ?** Un pointeur est une variable qui contient une adresse : il peut valoir `nullptr` et pointer ailleurs ensuite. Une référence est un autre nom d'un objet existant : jamais nulle, jamais réassignée, et s'utilise sans `*` ni `->`. Dans le projet : les pricers stockent un `Option*` (le constructeur de `CRRPricer` vérifie `option == nullptr`). `MT::getInstance()` renvoie une référence `MT&` vers l'instance unique.

**A04. Rôle d'un constructeur ?** Il est appelé automatiquement à la création de l'objet et le met dans un état valide : il initialise les attributs et vérifie les arguments. Dans le projet : `EuropeanVanillaOption(expiry, strike)` lance une exception si l'un est négatif ; `CRRPricer(...)` refuse les paramètres avec arbitrage (il faut D < R < U), refuse les options asiatiques et dimensionne l'arbre avec `_H.setDepth(_depth)`.

**A05. Rôle d'un destructeur ?** Il est appelé automatiquement quand l'objet est détruit (fin de portée ou `delete`) et libère ce que l'objet possède. Dans le projet : `MT::~MT()` à la fin du programme ; `Option::~Option()` est `virtual` (voir B05). Comme on utilise `std::vector`, la mémoire est libérée toute seule par le destructeur du vecteur.

**A06. Membre public ou private ?** Un membre public est accessible depuis n'importe quel code ; un membre private seulement depuis les méthodes de la classe (et ses classes `friend`). `protected` ajoute l'accès aux classes dérivées. Dans le projet : `_expiry` et `_strike` sont private ; `getStrike()` est protected dans `EuropeanVanillaOption.h`, donc `CallOption` peut l'appeler mais pas le code extérieur. `BlackScholesPricer` est `friend` pour lire `_strike`.

**A07. `const` après la signature d'une méthode ?** La méthode promet de ne pas modifier l'objet. On peut donc l'appeler sur un objet `const`, et le compilateur refuse toute modification d'attribut dedans. Dans le projet : `getExpiry() const`, `BinaryTree::getNode() const`, `BlackScholesPricer::operator()() const`. À l'inverse, `CRRPricer::get(n, i)` n'est pas const car il peut lancer `compute()`, qui remplit l'arbre.

**A08. Pourquoi séparer .h et .cpp ?** Le .h déclare l'interface (ce que les autres fichiers ont besoin de connaître), le .cpp contient l'implémentation. Chaque .cpp se compile séparément : modifier une implémentation ne recompile pas tout, et on évite les définitions en double à l'édition de liens. Dans le projet : `Option.h` / `Option.cpp`, `MT.h` / `MT.cpp`. Exception : `BinaryTree.h` est entièrement dans le .h car un template doit être visible là où il est instancié (et `CRRPricer.h` aussi, par choix).

**A09. Rôle de `#pragma once` ?** Il empêche qu'un même en-tête soit inclus deux fois dans une unité de compilation, ce qui provoquerait une redéfinition de classe. Les gardes `#ifndef X_H / #define X_H / #endif` font la même chose à la main. Dans le projet : `MT.h` et `AsianOption.h` utilisent `#pragma once`, les autres des gardes. Piège vécu : deux fichiers différents avec la même garde (`OPTION_H` dans deux versions d'`Option`) font ignorer le second en silence ; c'est ce qu'on a corrigé en fusionnant les versions.

**A10. Surcharge ou redéfinition ?** La surcharge (overloading), c'est plusieurs fonctions de même nom avec des paramètres différents, choisies à la compilation. La redéfinition (overriding), c'est une classe dérivée qui remplace une méthode virtuelle de sa mère, avec la même signature, choisie à l'exécution. Dans le projet : surcharge = les deux constructeurs de `BlackScholesPricer` (vanille / digitale) et les deux de `CRRPricer` (U, D, R / r, sigma) ; redéfinition = `payoff()` dans `CallOption` et `PutOption`.

**A11. Intérêt de la liste d'initialisation ?** Les attributs sont construits directement avec la bonne valeur, au lieu d'être construits puis réaffectés. Elle est obligatoire pour appeler le constructeur de la classe mère, et pour les attributs `const` ou références. Dans le projet : `EuropeanVanillaOption(...) : Option(expiry), _strike(strike)`. Sans elle, on ne pourrait pas initialiser `_expiry`, qui est private dans `Option`.

**A12. `std::vector` plutôt qu'un tableau fixe ?** Sa taille est choisie à l'exécution et peut changer, il libère sa mémoire tout seul, et il connaît sa taille (`size()`). Dans le projet : la profondeur N de l'arbre n'est connue qu'à l'exécution, et chaque ligne a une taille différente (n + 1), d'où `std::vector<std::vector<T>> _tree`.

**A13. `push_back()` ou `resize()` ?** `push_back(x)` ajoute un élément à la fin (taille + 1). `resize(n)` fixe directement la taille à n : il ajoute des éléments par défaut `T()` ou supprime ceux en trop. Dans le projet : `generate()` fait `path.push_back(S)` à chaque date simulée ; `BinaryTree::setDepth()` fait `_tree.resize(_depth + 1)` puis `_tree[n].resize(n + 1)`.

**A14. Un `new` jamais libéré ?** C'est une fuite mémoire : la mémoire reste réservée jusqu'à la fin du programme et le destructeur n'est jamais appelé. Répété dans une boucle, le programme consomme de plus en plus de mémoire. Dans le projet : aucun `new`. Les pricers reçoivent un `Option*` qui pointe vers une option créée par l'appelant, ils ne la possèdent pas et ne doivent donc pas la `delete`.

**A15. `new` ou variable locale ?** Une variable locale vit sur la pile et est détruite automatiquement à la fin du bloc. Un objet créé avec `new` vit sur le tas jusqu'à ce qu'on fasse `delete`, et on le manipule via un pointeur. Dans le projet : `CallOption callOpt(5.0, K);` dans les tests est locale, et on passe `&callOpt` au pricer. Le `std::vector<double> path` de `generate()` est local, donc détruit à chaque tour de boucle.

## B. Conception orientée objet

La hiérarchie à avoir en tête (les pricers sont à côté et reçoivent une option) :

- `Option` (abstraite : `payoff` virtuelle pure ; `payoffPath`, `isAsianOption`, `isAmericanOption`)
  - `EuropeanVanillaOption` (abstraite : `GetOptionType` virtuelle pure) → `CallOption`, `PutOption`
  - `EuropeanDigitalOption` (abstraite) → `EuropeanDigitalCallOption`, `EuropeanDigitalPutOption`
  - `AsianOption` (abstraite) → `AsianCallOption`, `AsianPutOption`
  - `AmericanOption` (abstraite) → `AmericanCallOption`, `AmericanPutOption`
- Pricers : `BlackScholesPricer` (vanilles et digitales), `CRRPricer` (utilise `BinaryTree<double>` et `BinaryTree<bool>`), `BlackScholesMCPricer` (utilise le singleton `MT`)

**B01. Pourquoi `Option` est-elle abstraite ?** Parce qu'elle déclare `virtual double payoff(double) = 0` : une « option » en général n'a pas de payoff défini, seul un call ou un put en a un. On ne peut donc pas écrire `Option o(1.0);`, mais on peut manipuler des `Option*`.

**B02. Méthode virtuelle pure ?** Une méthode virtuelle déclarée avec `= 0`, sans implémentation dans la classe. Elle impose à toute classe dérivée concrète de la définir, et rend la classe qui la contient abstraite. Dans le projet : `payoff(double)` dans `Option`, `GetOptionType()` dans `EuropeanVanillaOption` et `EuropeanDigitalOption`.

**B03. Intérêt de l'héritage entre `Option` et ses dérivées ?** On factorise ce qui est commun (`_expiry`, `getExpiry()`, `payoffPath()` par défaut) et on définit une interface commune. Les pricers sont écrits une fois pour `Option*` et marchent pour toutes les options, y compris celles ajoutées plus tard (digitales, américaines).

**B04. Polymorphisme : exemple ?** Un même appel exécute un code différent selon le type réel de l'objet, décidé à l'exécution grâce aux méthodes virtuelles. Dans le projet : dans `CRRPricer::compute()`, `_option->payoff(stockPrice(N, i))` appelle le payoff du call, du put, de la digitale ou de l'américaine selon l'objet reçu ; `_option->isAmericanOption()` décide s'il faut comparer à la valeur intrinsèque. Dans `generate()`, `_option->payoffPath(path)` prend la version d'`Option` (dernier point) ou celle d'`AsianOption` (moyenne).

**B05. Pourquoi un destructeur virtuel dans `Option` ?** Si on détruit un objet dérivé via un pointeur `Option*` (`delete p;`) et que le destructeur n'est pas virtuel, seul `~Option()` est appelé : la partie dérivée n'est pas détruite (comportement indéfini, fuites). Avec `virtual ~Option()`, on appelle d'abord le destructeur de la classe réelle, puis celui d'`Option`. Dans le projet : `virtual ~Option();` dans `Option.h`.

**B06. Rôle de `override` ?** Il dit au compilateur « cette méthode redéfinit une méthode virtuelle de la classe mère ». Si la signature ne correspond pas (faute de frappe, `const` oublié), on a une erreur de compilation au lieu d'une nouvelle méthode créée en silence. Dans le projet : `double payoff(double) override;` dans `CallOption.h`, `bool isAsianOption() override;` dans `AsianOption.h`, `bool isAmericanOption() override;` dans `AmericanOption.h`.

**B07. Ordre des constructeurs pour une classe dérivée ?** De la base vers la dérivée : pour `CallOption`, d'abord `Option`, puis `EuropeanVanillaOption`, puis `CallOption`. À chaque niveau, les attributs sont construits avant le corps du constructeur. C'est pour ça que la liste d'initialisation commence par `Option(expiry)`.

**B08. Ordre des destructeurs ?** L'inverse : `~CallOption()`, puis `~EuropeanVanillaOption()`, puis `~Option()`. On détruit d'abord ce qui a été construit en dernier, car la partie dérivée peut dépendre de la partie de base.

**B09. Pourquoi séparer options et pricers ?** Une option décrit un contrat (maturité, strike, payoff) ; un pricer décrit un modèle et une méthode de calcul. On peut ainsi pricer la même option avec plusieurs méthodes et ajouter une option ou un pricer sans toucher à l'autre côté. Dans le projet : le même `CallOption` est pricé par `BlackScholesPricer`, `CRRPricer` et `BlackScholesMCPricer`, ce qui permet de comparer les trois prix (partie IV, section 8).

**B10. Pourquoi `BinaryTree` est un template ?** La structure (un arbre recombinant de profondeur N) ne dépend pas du type stocké. Un seul code sert pour `BinaryTree<double>` (les prix H(n, i)) et `BinaryTree<bool>` (la politique d'exercice des options américaines), sans dupliquer la classe.

**B11. Pourquoi des attributs privés ?** C'est l'encapsulation : la classe contrôle seule ses données et garantit leur cohérence. On ne peut pas mettre un strike négatif après la construction, ni modifier `_nbPaths` de l'extérieur (seulement le lire avec `getNbPaths()`). On peut aussi changer la représentation interne sans casser le code qui utilise la classe.

**B12. Pourquoi surcharger `operator()` dans un pricer ?** Le pricer s'utilise comme une fonction : `pricer()` donne le prix, ce qui est lisible et naturel. On peut aussi lui donner des paramètres. Dans le projet : `CRRPricer::operator()(bool closed_form = false)` donne le prix par l'arbre, ou par la formule fermée avec `pricer(true)`.

**B13. Peut-on manipuler un `CallOption` via un `Option*` ?** Oui : l'héritage est public, donc un `CallOption` « est une » `Option` et la conversion `CallOption*` vers `Option*` est implicite. Les appels virtuels (`payoff`) vont à la version de `CallOption`. En revanche, on ne voit que l'interface d'`Option` : pour appeler `getTimeSteps()`, `generate()` doit convertir en `AsianOption*` avec `static_cast`. Dans le projet : `CRRPricer callPricer(&callOpt, ...)` dans `CRR_Pricer.cpp`.

**B14. Intérêt de la classe intermédiaire `EuropeanVanillaOption` ?** Elle regroupe ce que call et put ont en commun et que les autres options n'ont pas : le strike, sa vérification (≥ 0), `GetOptionType()`. `BlackScholesPricer` peut ainsi exiger un `EuropeanVanillaOption*` : le compilateur refuse qu'on lui passe une option asiatique. Même logique pour `EuropeanDigitalOption`, qui a son propre constructeur de `BlackScholesPricer`.

**B15. Une dérivée qui ne redéfinit pas une virtuelle pure ?** Elle reste abstraite : impossible de l'instancier, `CallOption c(1, 100);` ne compilerait plus. C'est voulu pour `EuropeanVanillaOption` (elle ne définit pas `payoff`), ce serait une erreur pour `CallOption`.

## C. Raisonnement algorithmique

**C01. Pourquoi un arbre binomial dans le modèle CRR ?** À chaque pas, le sous-jacent monte (× (1+U)) ou descend (× (1+D)) : deux issues possibles, donc un arbre binaire. Comme « montée puis descente » donne le même prix que « descente puis montée », les branches se rejoignent (arbre recombinant) : le nœud (n, i) ne dépend que du nombre i de montées, d'où S(n, i) = S0 (1+U)^i (1+D)^(n−i). Dans le projet : `CRRPricer::stockPrice(n, i)`.

**C02. Pourquoi partir de la maturité ?** On ne connaît la valeur de l'option avec certitude qu'à maturité : c'est son payoff. Ensuite, chaque nœud se calcule à partir de ses deux successeurs (espérance risque-neutre actualisée). On remonte donc de n = N jusqu'à n = 0, et H(0, 0) est le prix (induction arrière). Dans le projet : `compute()` remplit la ligne N avec `payoff(stockPrice(N, i))`, puis boucle `for (n = N-1; n >= 0; --n)` avec H(n, i) = [q H(n+1, i+1) + (1−q) H(n+1, i)] / (1+R).

**C03. Combien de nœuds à la profondeur n ?** n + 1 nœuds (i = 0 à n montées). Dans le projet : `_tree[n].resize(n + 1)` dans `setDepth()`.

**C04. Complexité mémoire quand la profondeur augmente ?** Au total 1 + 2 + … + (N+1) = (N+1)(N+2)/2 nœuds : la mémoire croît en O(N²), quadratique. Sans recombinaison, ce serait 2^(N+1) − 1 nœuds, exponentiel. Notre bonus `priceWithVector()` (méthode privée de `CRRPricer`) descend à O(N) avec un seul vecteur qu'on écrase, mais on perd les H(n, i) intermédiaires (plus de `get(n, i)`). Le temps de calcul reste O(N²) dans les deux cas.

**C05. Adapter CRR à une option américaine ?** Même induction arrière, mais à chaque nœud on compare la valeur de continuation (la formule européenne) à la valeur intrinsèque h(S(n, i)), et on garde le maximum : H(n, i) = max(continuation, h(S(n, i))). À maturité, rien ne change : H(N, i) = h(S(N, i)). Dans le projet : dans `compute()`, si `_option->isAmericanOption()`, on calcule `intrinsic = _option->payoff(stockPrice(n, i))` puis `_H.setNode(n, i, std::max(continuation, intrinsic))`. La formule fermée (`pricer(true)`) lance une exception pour une américaine, car elle ne vaut que pour les européennes.

**C06. Rôle du `BinaryTree<bool>` ?** Il stocke la politique d'exercice : pour chaque nœud, `true` s'il est optimal d'exercer, `false` sinon. Il a exactement la forme de l'arbre des prix, d'où la réutilisation du template. Dans le projet : `_exercise`, rempli pendant `compute()` et lu avec `getExercise(n, i)`.

**C07. Comment savoir si l'exercice anticipé est optimal à un nœud ?** On compare : si la valeur intrinsèque est supérieure ou égale à la valeur de continuation, exercer tout de suite rapporte au moins autant qu'attendre, donc on exerce (l'énoncé dit « supérieure ou égale »). Dans le projet : `_exercise.setNode(n, i, intrinsic >= continuation)`. Pour un put américain, cela arrive quand le sous-jacent est assez bas ; c'est pourquoi un put américain vaut plus que le put européen (environ 8,05 contre 7,96 avec S0 = 100, K = 101, r = 1 %, σ = 20 %, T = 1).

**C08. Principe de Monte Carlo ?** Le prix est l'espérance actualisée du payoff sous la probabilité risque-neutre. On simule beaucoup de scénarios indépendants du sous-jacent, on calcule le payoff de chacun, on fait la moyenne et on actualise. La loi des grands nombres garantit la convergence vers le vrai prix. Dans le projet : `BlackScholesMCPricer::generate(nb_paths)` avec les tirages de `MT::rand_norm()`.

**C09. Pourquoi ne pas simuler toute la trajectoire pour une européenne vanille ?** Son payoff ne dépend que de S_T. Sous Black-Scholes, on sait tirer S_T directement en un seul pas : S_T = S0 exp((r − σ²/2) T + σ √T Z). Les dates intermédiaires ne servent à rien. Dans le projet : si l'option n'est pas asiatique, `dates = {_option->getExpiry()}`, donc m = 1.

**C10. Pourquoi plusieurs valeurs le long de la trajectoire pour une asiatique ?** Son payoff porte sur la moyenne des prix aux dates t1, …, tm : il faut donc connaître le prix à chacune de ces dates. On les simule pas à pas, chaque prix partant du précédent. Dans le projet : `dates = getTimeSteps()` puis la boucle `for (double t : dates)` avec `dt = t - t_prec`.

**C11. Payoff asiatique ou européen ?** Européen : h(S_T), seul le dernier prix compte. Asiatique : h(moyenne de S_t1, …, S_tm), on applique le même type de fonction à la moyenne. Dans le projet : `Option::payoffPath()` renvoie `payoff(path.back())` ; `AsianOption::payoffPath()` calcule la moyenne puis appelle `payoff(moyenne)`.

**C12. Faut-il garder toutes les trajectoires en mémoire ?** Non. Pour la moyenne et l'intervalle de confiance, il suffit de deux sommes cumulées : la somme des payoffs actualisés et la somme de leurs carrés, plus le nombre de trajectoires. La mémoire reste constante, quel que soit le nombre de simulations, et l'énoncé l'impose (« no path should be stored »). Dans le projet : `_sum`, `_sumSq` et `_nbPaths` ; le vecteur `path` est local à la boucle.

**C13. Quand on augmente le nombre de simulations ?** L'estimation se rapproche du vrai prix et l'intervalle de confiance se resserre, en 1/√n : il faut 4 fois plus de simulations pour diviser l'erreur par 2. Le temps de calcul augmente linéairement.

**C14. Rôle de l'intervalle de confiance ?** Il mesure la précision de l'estimation : le vrai prix est dans [moyenne − 1,96 s/√n, moyenne + 1,96 s/√n] avec 95 % de confiance (s = écart-type empirique). Il permet de vérifier que le prix Black-Scholes exact tombe bien dedans. Dans le projet : `confidenceInterval()` calcule la variance avec `(_sumSq - n * mean²) / (n - 1)`.

**C15. Pourquoi actualiser la moyenne des payoffs ?** Le payoff est versé à maturité T, alors qu'on veut le prix aujourd'hui. Un euro en T vaut e^(−rT) euro aujourd'hui, d'où H0 = e^(−rT) E[payoff]. Dans le projet : `discount = std::exp(-_r * T)` dans `generate()`, appliqué à chaque payoff avant de l'ajouter à `_sum`.

## Questions bonus probables sur nos ajouts

**CRR comme approximation de Black-Scholes.** Le second constructeur `CRRPricer(option, depth, asset_price, r, volatility)` découpe [0, T] en N pas de longueur h = T/N et pose U = e^((r + σ²/2)h + σ√h) − 1, D = e^((r + σ²/2)h − σ√h) − 1, R = e^(rh) − 1. Pour un call vanille, le prix CRR converge vers Black-Scholes (7,9679 avec N = 4000 contre 7,9679 en formule fermée).

**Pourquoi le CRR oscille pour une digitale ?** Le payoff d'une digitale est discontinu (il saute de 0 à 1 en K). Selon N, un nœud final tombe juste au-dessus ou juste en dessous de K, donc le prix CRR oscille autour du prix Black-Scholes (entre 0,451 et 0,469 pour 0,456) au lieu de converger régulièrement.

**Digitales en Black-Scholes.** Digital call = e^(−rT) N(d2), digital put = e^(−rT) N(−d2), donc call + put = e^(−rT). Delta du digital call = e^(−rT) φ(d2) / (S σ √T), celui du put est l'opposé.

## Conformité du rendu (état au 02/12)

Les doublons de classes, les `main()` en double et les fichiers `_T` de la partie IV ont été corrigés (branche `fix_bugs_et_conflits`). Le projet complet compile sans avertissement.

| Point | État |
| --- | --- |
| Une seule version de chaque classe (`Option`, `CRRPricer`…) | Fait |
| Aucun `main()` dans le rendu | `main()` uniquement dans `test_main.cpp` : retirer `test_main.cpp` et `CRR_Pricer.cpp` du ZIP |
| Pas de membre public en plus | `priceWithVector()` est privée ; `getStrike()` protégée dans les digitales |
| `BlackScholesPricer` gère les digitales (partie II 4.3) | Fait (second constructeur) |
| `CRRPricer` refuse les asiatiques (partie III) | Fait |
| Partie IV (américaines, `getExercise`, constructeur r / σ) | Fait |

Pour le ZIP : uniquement les `.h` et `.cpp` (pas `CMakeLists.txt`, `README.md`, `.gitignore`, `docs/`, ni les fichiers de test), moins de 1 Mo, nommé avec les noms de famille de tous les membres par ordre alphabétique (ex. `DUPONT_MARTIN_ROBERT.zip`). Objet du mail : « C++ for Finance project 2026 », envoyé par le représentant avec les coéquipiers en copie, avant le mardi 22/12/2026 à 11h00.
