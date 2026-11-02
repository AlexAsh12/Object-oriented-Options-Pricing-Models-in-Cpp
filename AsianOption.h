#pragma once
#include <vector>
#include "Option.h"

class AsianOption : public Option
{
public:
    // timeSteps = (t1, ..., tm), la maturite T est le dernier element
    AsianOption(std::vector<double> timeSteps);
    std::vector<double> getTimeSteps() const;

    // Payoff sur la moyenne du chemin ; final = les classes filles ne peuvent plus la redefinir
    double payoffPath(std::vector<double> path) final;
    bool isAsianOption() override;

private:
    std::vector<double> _timeSteps;
};
