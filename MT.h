// Singleton qui contient l'unique generateur Mersenne-Twister du programme
#pragma once
#include <random>
#include <cmath>

class MT
{
public:
    // Interdit la copie : sinon on pourrait dupliquer l'instance
    MT(const MT&) = delete;
    MT& operator=(const MT&) = delete;
    static double rand_unif();
    static double rand_norm();

private:
    // Seul moyen d'acceder a l'instance : cree l'objet au premier appel, le renvoie ensuite
    static MT& getInstance();

    // Acces au generateur encapsule
    std::mt19937& getGenerator();

    // Constructeur/destructeur prives : personne dehors ne peut faire "MT m;"
    MT();
    ~MT();

    std::mt19937 _gen;
};
