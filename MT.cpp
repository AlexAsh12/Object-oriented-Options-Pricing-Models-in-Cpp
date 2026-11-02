#include "MT.h"
#include <iostream>
#include <cmath>

MT::MT() : _gen(std::random_device{}())
{
    std::cout << "[MT] constructeur appele" << std::endl;
}

MT::~MT()
{
    std::cout << "[MT] destructeur appele" << std::endl;
}

MT& MT::getInstance()
{
    // Variable locale statique : construite une seule fois (au premier appel),
    // detruite automatiquement a la fin du programme
    static MT instance;
    return instance;
}

std::mt19937& MT::getGenerator()
{
    return _gen;
}

double MT::rand_norm()
{
    std::normal_distribution<double> dis(0.0, 1.0); //loi normale centrée réduite 
    return dis(getInstance().getGenerator()); //tirage avec le générateur unique
}

double MT::rand_unif()
{
    std::uniform_real_distribution<double> dis(0.0, 1.0);
    return dis(getInstance().getGenerator());
}