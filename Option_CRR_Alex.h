#ifndef OPTION_H
#define OPTION_H

#include <stdexcept>

// Classe de base
class Option {
private:
    double _expiry;
public:
    Option(double expiry) : _expiry(expiry) {}
    virtual ~Option() = default;

    double getExpiry() const { return _expiry; }

    // Methode VIRTUELLE PURE : payoff h(S)
    virtual double payoff(double S) = 0;
};

enum optionType { call, put };

//  Options vanilles
class EuropeanVanillaOption : public Option {
private:
    double _strike;
public:
    EuropeanVanillaOption(double expiry, double strike)
    : Option(expiry), _strike(strike) {
        if (expiry < 0 || strike < 0)
            throw std::invalid_argument("expiry et strike doivent etre >= 0");
    }
    double getStrike() const { return _strike; }
    virtual optionType GetOptionType() const = 0; // reste abstraite
    friend class BlackScholesPricer;
};

class CallOption : public EuropeanVanillaOption {
public:
    CallOption(double T, double K) : EuropeanVanillaOption(T, K) {}
    double payoff(double S) override { return S > getStrike() ? S - getStrike() : 0.0; }
    optionType GetOptionType() const override { return call; }
};

class PutOption : public EuropeanVanillaOption {
public:
    PutOption(double T, double K) : EuropeanVanillaOption(T, K) {}
    double payoff(double S) override { return getStrike() > S ? getStrike() - S : 0.0; }
    optionType GetOptionType() const override { return put; }
};

//  Options digitales (partie 4.3)
// Meme structure que EuropeanVanillaOption, seul le payoff change :
//   Digital Call : h(z) = 1 si z >= K, 0 sinon
//   Digital Put  : h(z) = 1 si z <= K, 0 sinon
class EuropeanDigitalOption : public Option {
private:
    double _strike;
public:
    EuropeanDigitalOption(double expiry, double strike)
    : Option(expiry), _strike(strike) {
        if (expiry < 0 || strike < 0)
            throw std::invalid_argument("expiry et strike doivent etre >= 0");
    }
    double getStrike() const { return _strike; }
    virtual optionType GetOptionType() const = 0; // reste abstraite
    friend class BlackScholesPricer;
};

class EuropeanDigitalCallOption : public EuropeanDigitalOption {
public:
    EuropeanDigitalCallOption(double T, double K) : EuropeanDigitalOption(T, K) {}
    double payoff(double S) override { return S >= getStrike() ? 1.0 : 0.0; }
    optionType GetOptionType() const override { return call; }
};

class EuropeanDigitalPutOption : public EuropeanDigitalOption {
public:
    EuropeanDigitalPutOption(double T, double K) : EuropeanDigitalOption(T, K) {}
    double payoff(double S) override { return S <= getStrike() ? 1.0 : 0.0; }
    optionType GetOptionType() const override { return put; }
};

#endif
