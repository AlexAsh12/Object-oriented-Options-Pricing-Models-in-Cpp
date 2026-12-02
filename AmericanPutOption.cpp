#include "AmericanPutOption.h"
#include <algorithm>

AmericanPutOption::AmericanPutOption(double expiry, double strike):
    AmericanOption(expiry, strike){}

double AmericanPutOption::payoff(double z) {
    double k = getStrike();
    double v_payoff;
    v_payoff = std::max(k-z, 0.0);
    return v_payoff;
}