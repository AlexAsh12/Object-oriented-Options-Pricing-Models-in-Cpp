#include "EuropeanVanillaOption.h"
#ifndef PUTOPTION_H
#define PUTOPTION_H



class PutOption: public EuropeanVanillaOption {
public:
    PutOption(double expiry, double strike);
    double payoff(double) override;
    optionType GetOptionType() override;
};



#endif //PUTOPTION_H
