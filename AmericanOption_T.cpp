#include "AmericanOption.h"
#include <stdexcept>

AmericanOption::AmericanOption(double expiry, double strike):
    Option(expiry), _strike(strike) {
    if(expiry<0) {
        throw std::invalid_argument("Expiry must be positive");
    }
    if(strike<0) {
        throw std::invalid_argument("Strike must be positive");
    }
}

AmericanOption::~AmericanOption() {}

bool AmericanOption::isAmericanOption() {
    return true;
}

double AmericanOption::getStrike() const {
    return _strike;
}