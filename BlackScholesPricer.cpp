
#include "BlackScholesPricer.h"
#include <cmath>

BlackScholesPricer::BlackScholesPricer(EuropeanVanillaOption* option, double asset_price, double interest_rate, double volatility):
    _option(option), _asset_price(asset_price), _interest_rate(interest_rate), _volatility(volatility){}

double BlackScholesPricer::normale(double x) const {
    return 0.5 * std::erfc(-x/std::sqrt(2.0));
}

double BlackScholesPricer::operator()() const {
    double s = _asset_price;
    double r = _interest_rate;
    double sigma = _volatility;
    double t = _option->getExpiry();
    double k = _option->_strike;
    double prix;
    if(t == 0) {
        prix=_option->payoff(s);
    }
    else {
        double d1;
        double d2;
        d1 = (std::log(s/k)+(r+sigma*sigma/2)*t)/(sigma*std::sqrt(t));
        d2 = d1-sigma*std::sqrt(t);
        if(_option->GetOptionType()==EuropeanVanillaOption::optionType::call) {
            prix = s*normale(d1)-k*std::exp(-r*t)*normale(d2);
        }
        else {
            prix = k*std::exp(-r*t)*normale(-d2)-s*normale(-d1);
        }
    }
    return prix;
}

double BlackScholesPricer::delta() const {
    double s = _asset_price;
    double r = _interest_rate;
    double sigma = _volatility;
    double t = _option->getExpiry();
    double k = _option->_strike;
    double delta;
    if(t==0) {
        if(_option->GetOptionType()==EuropeanVanillaOption::optionType::call) {
            if(s>k) {
                delta=1;
            }
            else {
                delta=0;
            }
        }
        else {
            if(s<k) {
                delta=-1;
            }
            else {
                delta=0;
            }
        }
    }
    else {
        double d1;
        d1 = (std::log(s/k)+(r+sigma*sigma/2)*t)/(sigma*std::sqrt(t));
        if(_option->GetOptionType()==EuropeanVanillaOption::optionType::call) {
            delta = normale(d1);
        }
        else {
            delta = normale(d1)-1;
        }
    }
    return delta;
}


