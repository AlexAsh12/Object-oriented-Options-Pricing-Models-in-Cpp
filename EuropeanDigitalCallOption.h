#ifndef EUROPEANDIGITALCALLOPTION_H
#define EUROPEANDIGITALCALLOPTION_H

#include "EuropeanDigitalOption.h"

// Digital Call : h(z) = 1 si z >= K, 0 sinon
class EuropeanDigitalCallOption: public EuropeanDigitalOption {
public:
    EuropeanDigitalCallOption(double expiry, double strike);
    double payoff(double) override;
    optionType GetOptionType() override;
};

#endif //EUROPEANDIGITALCALLOPTION_H
