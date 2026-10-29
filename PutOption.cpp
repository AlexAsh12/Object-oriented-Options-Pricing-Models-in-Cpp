
#include "PutOption.h"
#include <algorithm>

PutOption::PutOption(double expiry, double strike):
    EuropeanVanillaOption(expiry, strike){}

double PutOption::payoff(double z) {
    double k = getStrike();
    double v_payoff;
    v_payoff=std::max(k-z,0.0);
    return v_payoff;
}

PutOption::optionType PutOption::GetOptionType() {
    return optionType::put;
}