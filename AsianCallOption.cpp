#include "AsianCallOption.h"
#include <algorithm>

// On construit d'abord la partie AsianOption (avec les dates), puis on stocke K
AsianCallOption::AsianCallOption(std::vector<double> timeSteps, double strike)
    : AsianOption(timeSteps), _strike(strike)
{
}

double AsianCallOption::payoff(double z)
{
    return std::max(z - _strike, 0.0);
}
