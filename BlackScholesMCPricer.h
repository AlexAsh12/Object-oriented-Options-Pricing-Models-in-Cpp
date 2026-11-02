#pragma once
#include <vector>
#include "Option.h"

class BlackScholesMCPricer
{
public:
    BlackScholesMCPricer(Option* option, double initial_price, double interest_rate, double volatility);
    
    //la méthode gérérer
    void generate(int nb_paths);

    // Renvoie l'estimation courante (ne fait aucun tirage)
    double operator()() const;

    // Intervalle de confiance a 95% : {borne basse, borne haute}
    std::vector<double> confidenceInterval() const;

    long getNbPaths() const;

private:
    long _nbPaths;        // compteur privé de nombres de chemins 
    double  _S0, _r, _sigma;  // prix initial, taux, volatilité
    Option* _option;
    double _sum;    // somme des echantillons X_i
    double _sumSq;  // somme des X_i^2 (pour la variance)
};
