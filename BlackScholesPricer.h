#include "EuropeanVanillaOption.h"
#ifndef BLACKSCHOLESPRICER_H
#define BLACKSCHOLESPRICER_H



class BlackScholesPricer {
public:
    BlackScholesPricer(EuropeanVanillaOption* option, double asset_price, double interest_rate, double volatility);
    double operator()() const;
    double delta() const;
private:
    EuropeanVanillaOption* _option;
    double _asset_price;
    double _interest_rate;
    double _volatility;
    double normale(double) const;
};



#endif //BLACKSCHOLESPRICER_H
