#include "BlackScholesMCPricer.h"
#include "MT.h"
#include "Option.h"
#include "AsianOption.h"
#include <cmath>
#include <stdexcept>

BlackScholesMCPricer::BlackScholesMCPricer(Option* option, double initial_price, double interest_rate, double volatility)
    : _nbPaths(0), _S0(initial_price), _r(interest_rate), _sigma(volatility), _option(option), _sum(0.0), _sumSq(0.0)
{
}

std::vector<double> BlackScholesMCPricer::confidenceInterval() const
{
    if (_nbPaths < 2)
        throw std::runtime_error("Pas assez de points pour un IC");
    double mean = _sum / _nbPaths;
    // Variance empirique non biaisee : (sum(X^2) - n * mean^2) / (n - 1)
    double var = (_sumSq - _nbPaths * mean * mean) / (_nbPaths - 1);
    // IC 95% : mean +/- 1.96 * sigma / sqrt(n)
    double halfWidth = 1.96 * std::sqrt(var / _nbPaths);
    return {mean - halfWidth, mean + halfWidth};
}

long BlackScholesMCPricer::getNbPaths() const
{
    return _nbPaths;
}

double BlackScholesMCPricer::operator()() const
{
    if (_nbPaths == 0)
        throw std::runtime_error("Aucun point genere : estimation indefinie");
    return _sum / _nbPaths;
}

void BlackScholesMCPricer::generate(int nb_paths)
{
    // A. Les dates (t1, ..., tm) : celles de l'option asiatique, ou juste {T} pour une europeenne (m = 1)
    std::vector<double> dates;
    if (_option->isAsianOption())
        dates = static_cast<AsianOption*>(_option)->getTimeSteps(); // Option n'a pas getTimeSteps, on convertit le pointeur
    else
        dates = {_option->getExpiry()};

    double T = _option->getExpiry();
    double discount = std::exp(-_r * T); // e^(-rT), le meme pour tous les chemins

    // B. On simule nb_paths chemins
    for (int i = 0; i < nb_paths; i++)
    {
        double S = _S0;
        double t_prec = 0.0;
        std::vector<double> path; // variable locale : aucun chemin n'est stocke dans l'objet

        for (double t : dates)
        {
            double dt = t - t_prec;
            double Z = MT::rand_norm();
            S = S * std::exp((_r - _sigma * _sigma / 2) * dt + _sigma * std::sqrt(dt) * Z);
            path.push_back(S);
            t_prec = t;
        }

        double X = discount * _option->payoffPath(path); // payoff actualise de ce chemin
        _sum += X;
        _sumSq += X * X;
    }

    // C. Mise a jour du compteur
    _nbPaths += nb_paths;
}