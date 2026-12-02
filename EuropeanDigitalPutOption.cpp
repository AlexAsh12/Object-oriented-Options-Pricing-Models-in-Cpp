#include "EuropeanDigitalPutOption.h"

EuropeanDigitalPutOption::EuropeanDigitalPutOption(double expiry, double strike):
    EuropeanDigitalOption(expiry, strike){}

double EuropeanDigitalPutOption::payoff(double z) {
    double k = getStrike();
    return (z <= k) ? 1.0 : 0.0;
}

EuropeanDigitalPutOption::optionType EuropeanDigitalPutOption::GetOptionType() {
    return optionType::put;
}
