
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


