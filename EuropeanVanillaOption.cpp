
#include "EuropeanVanillaOption.h"
#include <stdexcept>

EuropeanVanillaOption::EuropeanVanillaOption(double expiry, double strike):
    Option(expiry), _strike(strike) {
    if(expiry<0) {
        throw std::invalid_argument("Expiry must be positive");
    }
    if(strike<0) {
        throw std::invalid_argument("Strike must be positive");
    }
}

EuropeanVanillaOption::~EuropeanVanillaOption() {}

double EuropeanVanillaOption::getStrike() const {
    return _strike;
}

