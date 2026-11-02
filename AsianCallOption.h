#pragma once
#include <vector>
#include "AsianOption.h"

class AsianCallOption : public AsianOption
{
public:
    AsianCallOption(std::vector<double> timeSteps, double strike);

    // Redefinit la pure virtuelle de Option : h(z) = max(z - K, 0)
    // z = moyenne du chemin, calculee par AsianOption::payoffPath
    double payoff(double z) override;

private:
    double _strike;
};
