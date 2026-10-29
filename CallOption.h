#include "EuropeanVanillaOption.h"

#ifndef CALLOPTION_H
#define CALLOPTION_H



class CallOption: public EuropeanVanillaOption {
public:
    CallOption(double expiry, double strike);
    double payoff(double) override;
    optionType GetOptionType() override;
};



#endif //CALLOPTION_H
