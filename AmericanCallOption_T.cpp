#include "AmericanCallOption.h"
#include <algorithm>

AmericanCallOption::AmericanCallOption(double expiry, double strike):
    AmericanOption(expiry, strike){}

double AmericanCallOption::payoff(double z) {
    double k = getStrike();
    double v_payoff;
    v_payoff = std::max(z-k, 0.0);
    return v_payoff;
}