
#include "Option.h"

Option::Option(double expiry):
    _expiry(expiry){}

Option::~Option() {}

double Option::getExpiry() const {
    return _expiry;
}


