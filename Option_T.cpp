
#include "Option.h"

//Constructeur pour Option
Option::Option(double expiry):
    _expiry(expiry){}

//Destructeur pour option
Option::~Option() {}

//Fonction qui retourne expiry avec const pour confirmer qu'on ne le modifiera pas
double Option::getExpiry() const {
    return _expiry;
}

//Partie III : par defaut (option europeenne) le payoff ne depend que du dernier point du chemin, S_tm = S_T
double Option::payoffPath(std::vector<double> path) {
    return payoff(path.back());
}

//Partie III : false par defaut, AsianOption renvoie true
bool Option::isAsianOption() {
    return false;
}

//Partie IV : false par defaut, AmericanOption renvoie true
bool Option::isAmericanOption() {
    return false;
}