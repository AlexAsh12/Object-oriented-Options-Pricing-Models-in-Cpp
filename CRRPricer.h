#ifndef CRRPRICER_H
#define CRRPRICER_H

#include <cmath>
#include <stdexcept>
#include <vector>
#include <algorithm>
#include "BinaryTree.h"
#include "Option.h"

class CRRPricer {
private:
    Option* _option;           // option a pricer (call, put, ...)
    int _depth;                // N
    double _S0;                // prix initial de l'action
    double _U, _D, _R;         // up, down, taux sans risque (par pas de temps)
    BinaryTree<double> _H;     // _H(n, i) = prix de l'option au noeud (n, i)
    BinaryTree<bool> _exercise; // Partie IV : _exercise(n, i) = true si exercice optimal au noeud (n, i)
    bool _computed;            // true une fois que compute() a rempli l'arbre

    // Probabilite risque-neutre q = (R - D) / (U - D)
    double q() const { return (_R - _D) / (_U - _D); } 

    // Prix de l'action au noeud (n, i) : S(n, i) = S0 (1+U)^i (1+D)^(n-i)
    double stockPrice(int n, int i) const {
        return _S0 * std::pow(1.0 + _U, i) * std::pow(1.0 + _D, n - i);
    }

public:
    CRRPricer(Option* option, int depth, double asset_price,
              double up, double down, double interest_rate)
    : _option(option), _depth(depth), _S0(asset_price),
      _U(up), _D(down), _R(interest_rate), _computed(false)
    {
        if (option == nullptr)
            throw std::invalid_argument("CRRPricer : option nulle");
        if (option->isAsianOption())
            throw std::invalid_argument("CRRPricer : impossible de pricer une option asiatique");
        if (depth < 0)
            throw std::invalid_argument("CRRPricer : depth doit etre >= 0");
        if (asset_price <= 0)
            throw std::invalid_argument("CRRPricer : asset_price doit etre > 0");
        if (down <= -1.0)
            throw std::invalid_argument("CRRPricer : il faut D > -1");
        // Absence d'arbitrage si et seulement si D < R < U
        if (!(down < interest_rate && interest_rate < up))
            throw std::invalid_argument("CRRPricer : arbitrage possible, il faut D < R < U");

        _H.setDepth(_depth);   // arbre de profondeur N pour stocker les H(n, i)
        _exercise.setDepth(_depth); // Partie IV : arbre de profondeur N pour la condition d'exercice
    }

    // Partie IV : surcharge du constructeur pour approximer le modele de Black-Scholes
    CRRPricer(Option* option, int depth, double asset_price,
              double r, double volatility)
    : _option(option), _depth(depth), _S0(asset_price), _computed(false)
    {
        if (option == nullptr)
            throw std::invalid_argument("CRRPricer : option nulle");
        if (option->isAsianOption())
            throw std::invalid_argument("CRRPricer : impossible de pricer une option asiatique");
        if (depth <= 0)
            throw std::invalid_argument("CRRPricer : depth doit etre > 0");
        if (asset_price <= 0)
            throw std::invalid_argument("CRRPricer : asset_price doit etre > 0");
        if (volatility <= 0)
            throw std::invalid_argument("CRRPricer : volatility doit etre > 0");

        double h = _option->getExpiry() / _depth;
        _U = std::exp((r + 0.5 * volatility * volatility) * h + volatility * std::sqrt(h)) - 1.0;
        _D = std::exp((r + 0.5 * volatility * volatility) * h - volatility * std::sqrt(h)) - 1.0;
        _R = std::exp(r * h) - 1.0;

        if (!(_D < _R && _R < _U))
            throw std::invalid_argument("CRRPricer : arbitrage possible, il faut D < R < U");

        _H.setDepth(_depth);
        _exercise.setDepth(_depth);
    }

    // Procedure CRR (induction arriere)
    void compute() {
        double p = q();

        // A maturite N : H(N, i) = h(S(N, i))
        for (int i = 0; i <= _depth; ++i) {
            double payoff_N = _option->payoff(stockPrice(_depth, i));
            _H.setNode(_depth, i, payoff_N);
            _exercise.setNode(_depth, i, payoff_N > 0.0); // Partie IV : a maturite, continuation = 0
        }

        // De n = N-1 jusqu'a 0 :
        // H(n, i) = [ q H(n+1, i+1) + (1-q) H(n+1, i) ] / (1+R)
        for (int n = _depth - 1; n >= 0; --n) {
            for (int i = 0; i <= n; ++i) {
                double continuation = (p * _H.getNode(n + 1, i + 1)
                                     + (1.0 - p) * _H.getNode(n + 1, i)) / (1.0 + _R);
                // Partie IV : comparaison valeur intrinseque vs continuation pour option americaine
                if (_option->isAmericanOption()) {
                    double intrinsic = _option->payoff(stockPrice(n, i));
                    _exercise.setNode(n, i, intrinsic >= continuation);
                    _H.setNode(n, i, std::max(continuation, intrinsic));
                } else {
                    _exercise.setNode(n, i, false);
                    _H.setNode(n, i, continuation);
                }
            }
        }
        _computed = true;
    }

    // Renvoie H(n, i) (lance compute() si ce n'est pas encore fait)
    double get(int n, int i) {
        if (!_computed)
            compute();
        return _H.getNode(n, i);
    }

    // Partie IV : renvoie true si l'option americaine doit etre exercee au noeud (n, i)
    bool getExercise(int n, int i) {
        if (!_computed)
            compute();
        return _exercise.getNode(n, i);
    }

    // Prix de l'option H(0, 0).
    // closed_form = false : procedure CRR (arbre)
    // closed_form = true  : formule fermee
    //   H(0,0) = 1/(1+R)^N * sum_i [ N!/(i!(N-i)!) q^i (1-q)^(N-i) h(S(N,i)) ]
    double operator()(bool closed_form = false) {
        if (!closed_form) {
            if (!_computed)
                compute();
            return _H.getNode(0, 0);
        }
        // Partie IV : la formule fermee ne s'applique pas aux options americaines
        if (_option->isAmericanOption())
            throw std::invalid_argument("CRRPricer : formule fermee indisponible pour une option americaine");

        double p = q();
        double sum = 0.0;
        double binom = 1.0;   // C(N, 0) = 1, puis C(N, i+1) = C(N, i) * (N-i)/(i+1)
        for (int i = 0; i <= _depth; ++i) {
            sum += binom * std::pow(p, i) * std::pow(1.0 - p, _depth - i)
                 * _option->payoff(stockPrice(_depth, i));
            binom = binom * (_depth - i) / (i + 1);
        }
        return sum / std::pow(1.0 + _R, _depth);
    }

    // ================================================================
    // BONUS : deuxieme facon de calculer le prix, avec un simple vecteur
    // (methode publique en plus du sujet, ajoutee pour le bonus demande par le prof)
    // ================================================================
    // Meme procedure CRR (induction arriere), mais sans BinaryTree :
    // un seul vecteur V de taille N+1 qu'on ecrase colonne par colonne.
    //  - Au depart V[i] = H(N, i) = h(S(N, i)).
    //  - A l'etape n, pour i = 0..n (ordre CROISSANT) :
    //        V[i] = [ q V[i+1] + (1-q) V[i] ] / (1+R)
    //    V[i+1] n'a pas encore ete modifie a cette etape, il vaut donc
    //    toujours H(n+1, i+1) : on peut ecraser sur place.
    //  - A la fin, V[0] = H(0, 0) = prix de l'option.
    // Memoire : N+1 cases (O(N)) au lieu de (N+1)(N+2)/2 (O(N^2)),
    // mais on ne garde pas les H(n, i) intermediaires (pas de get(n, i)).
    double priceWithVector() const {
        double p = q();
        std::vector<double> V(_depth + 1);

        for (int i = 0; i <= _depth; ++i)
            V[i] = _option->payoff(stockPrice(_depth, i));

        for (int n = _depth - 1; n >= 0; --n)
            for (int i = 0; i <= n; ++i)
                V[i] = (p * V[i + 1] + (1.0 - p) * V[i]) / (1.0 + _R);

        return V[0];
    }
};

#endif
