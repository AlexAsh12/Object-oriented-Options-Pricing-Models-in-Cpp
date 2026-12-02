#include "EuropeanVanillaOption.h"
#include "EuropeanDigitalOption.h"
#ifndef BLACKSCHOLESPRICER_H
#define BLACKSCHOLESPRICER_H



class BlackScholesPricer {
public:
    BlackScholesPricer(EuropeanVanillaOption* option, double asset_price, double interest_rate, double volatility);
    //Partie II 4.3 : surcharge du constructeur pour les options digitales
    BlackScholesPricer(EuropeanDigitalOption* option, double asset_price, double interest_rate, double volatility);
    double operator()() const;
    double delta() const;
private:
    EuropeanVanillaOption* _option;         //nullptr si on price une option digitale
    EuropeanDigitalOption* _digital_option; //nullptr si on price une option vanille
    double _asset_price;
    double _interest_rate;
    double _volatility;
    double normale(double) const;
    double densite(double) const;           //densite de la loi normale centree reduite
    double prixDigital() const;
    double deltaDigital() const;
};



#endif //BLACKSCHOLESPRICER_H
