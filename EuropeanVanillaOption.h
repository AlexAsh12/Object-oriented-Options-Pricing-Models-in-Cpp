#include "Option.h"
#ifndef EUROPEANVANILLAOPTION_H
#define EUROPEANVANILLAOPTION_H



class EuropeanVanillaOption : public Option {
public:
    EuropeanVanillaOption(double expiry, double strike);
    ~EuropeanVanillaOption();
    enum class optionType{call, put};
    virtual optionType GetOptionType()=0;
protected:
    double getStrike() const;
private:
    double _strike;
    friend class BlackScholesPricer;
};



#endif //EUROPEANVANILLAOPTION_H
