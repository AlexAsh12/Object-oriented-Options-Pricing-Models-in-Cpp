#ifndef EUROPEANDIGITALPUTOPTION_H
#define EUROPEANDIGITALPUTOPTION_H

#include "EuropeanDigitalOption.h"

// Digital Put : h(z) = 1 si z <= K, 0 sinon
class EuropeanDigitalPutOption: public EuropeanDigitalOption {
public:
    EuropeanDigitalPutOption(double expiry, double strike);
    double payoff(double) override;
    optionType GetOptionType() override;
};

#endif //EUROPEANDIGITALPUTOPTION_H
