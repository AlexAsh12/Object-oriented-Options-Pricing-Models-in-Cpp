#include "EuropeanDigitalCallOption.h"

EuropeanDigitalCallOption::EuropeanDigitalCallOption(double expiry, double strike):
    EuropeanDigitalOption(expiry, strike){}

double EuropeanDigitalCallOption::payoff(double z) {
    double k = getStrike();
    return (z >= k) ? 1.0 : 0.0;
}

EuropeanDigitalCallOption::optionType EuropeanDigitalCallOption::GetOptionType() {
    return optionType::call;
}
