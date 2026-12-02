#ifndef AMERICANOPTION_H
#define AMERICANOPTION_H

#include "Option.h"

class AmericanOption : public Option {
public:
    AmericanOption(double expiry, double strike);
    virtual ~AmericanOption();
    bool isAmericanOption() override;
protected:
    double getStrike() const;
private:
    double _strike;
};

#endif //AMERICANOPTION_H