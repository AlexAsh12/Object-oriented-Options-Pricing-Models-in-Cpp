#include "AsianPutOption.h"
#include <algorithm>

// On construit d'abord la partie AsianOption (avec les dates), puis on stocke K
AsianPutOption::AsianPutOption(std::vector<double> timeSteps, double strike)
    : AsianOption(timeSteps), _strike(strike)
{
}

double AsianPutOption::payoff(double z)
{
    return std::max(_strike - z, 0.0);
}