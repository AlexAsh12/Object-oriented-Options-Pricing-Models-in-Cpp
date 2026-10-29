//
// Created by Remi Kordek on 29/10/2026.
//

#include "CallOption.h"
#include <algorithm>

CallOption::CallOption(double expiry, double strike):
    EuropeanVanillaOption(expiry, strike){}

double CallOption::payoff(double z) {
    double k = getStrike();
    double v_payoff;
    v_payoff = std::max(z-k,0.0);
    return v_payoff;
}

CallOption::optionType CallOption::GetOptionType() {
    return optionType::call;
}

