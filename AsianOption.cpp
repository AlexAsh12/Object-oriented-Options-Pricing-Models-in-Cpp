#include "AsianOption.h"

// On appelle le constructeur de Option avec T = tm (dernier element),
// car _expiry est prive dans Option
AsianOption::AsianOption(std::vector<double> timeSteps)
    : Option(timeSteps.back()), _timeSteps(timeSteps)
{
}

std::vector<double> AsianOption::getTimeSteps() const
{
    return _timeSteps;
}

double AsianOption::payoffPath(std::vector<double> path)
{
    // Moyenne arithmetique (1/m) * somme des S_tk
    double sum = 0.0;
    for (double s : path)
        sum += s;
    return payoff(sum / path.size());
}

bool AsianOption::isAsianOption()
{
    return true;
}
