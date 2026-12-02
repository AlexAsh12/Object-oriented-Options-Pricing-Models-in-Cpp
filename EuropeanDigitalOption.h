#ifndef EUROPEANDIGITALOPTION_H
#define EUROPEANDIGITALOPTION_H

#include "Option.h"

// Partie II 4.3 : meme structure que EuropeanVanillaOption, seul le payoff change
class EuropeanDigitalOption : public Option {
public:
    EuropeanDigitalOption(double expiry, double strike);
    ~EuropeanDigitalOption();
    enum class optionType{call, put};
    virtual optionType GetOptionType()=0;
protected:
    double getStrike() const;
private:
    double _strike;
    friend class BlackScholesPricer;
};

#endif //EUROPEANDIGITALOPTION_H
