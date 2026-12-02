// Fichier de tests (sans main) : a ne PAS mettre dans le zip rendu.
// Les fonctions sont appelees depuis test_main.cpp.
#include <iostream>
#include <cmath>
#include "CRRPricer.h"
#include "CallOption.h"
#include "PutOption.h"
#include "EuropeanDigitalCallOption.h"
#include "EuropeanDigitalPutOption.h"
#include "BlackScholesPricer.h"


void testBinaryTree()
{
    BinaryTree<double> tree;

    // STEP 1: Create a tree of depth 3
    tree.setDepth(3);

    std::cout << "Initial tree:" << std::endl;
    tree.display();

    // STEP 2: Set some values.
    tree.setNode(0, 0, 100.0);

    tree.setNode(1, 0, 90.0);
    tree.setNode(1, 1, 110.0);

    tree.setNode(2, 0, 81.0);
    tree.setNode(2, 1, 99.0);
    tree.setNode(2, 2, 121.0);

    std::cout << "\nTree with values:" << std::endl;
    tree.display();

    // STEP 3: Access a node.
    std::cout << "\nNode (2, 1) = "
              << tree.getNode(2, 1)
              << std::endl;

    // STEP 4: Increase the depth.
    tree.setDepth(5);

    std::cout << "\nAfter increasing depth:" << std::endl;
    tree.display();

    // STEP 5: Decrease the depth.
    tree.setDepth(2);

    std::cout << "\nAfter decreasing depth:" << std::endl;
    tree.display();
}

void testCRR()
{
    // Parametres : N = 5, S0 = 100, U = 5%, D = -4.5%, R = 1%, strike 101
    int N = 5;
    double S0 = 100.0, U = 0.05, D = -0.045, R = 0.01, K = 101.0;

    CallOption callOpt(5.0, K);
    PutOption  putOpt(5.0, K);

    CRRPricer callPricer(&callOpt, N, S0, U, D, R);
    CRRPricer putPricer(&putOpt, N, S0, U, D, R);

    std::cout << "\n=== CRR pricer ===" << std::endl;
    std::cout << "Call  CRR          : " << callPricer() << std::endl;
    std::cout << "Call  formule fermee: " << callPricer(true) << std::endl;
    std::cout << "Put   CRR          : " << putPricer() << std::endl;
    std::cout << "Put   formule fermee: " << putPricer(true) << std::endl;

    // Verification parite call-put : C - P = S0 - K / (1+R)^N
    std::cout << "C - P              : " << callPricer() - putPricer() << std::endl;
    std::cout << "S0 - K/(1+R)^N     : " << S0 - K / std::pow(1.0 + R, N) << std::endl;

    std::cout << "\nH(n, i) du call :" << std::endl;
    for (int n = 0; n <= N; ++n) {
        for (int i = 0; i <= n; ++i)
            std::cout << callPricer.get(n, i) << " ";
        std::cout << std::endl;
    }

    // Cas avec arbitrage : R n'est pas entre D et U
    try {
        CRRPricer bad(&callOpt, N, S0, 0.05, -0.045, 0.10);
    } catch (const std::exception& e) {
        std::cout << "\nErreur attendue : " << e.what() << std::endl;
    }
}

void testDigital()
{
    // Options digitales (partie 4.3) avec les memes parametres
    int N = 5;
    double S0 = 100.0, U = 0.05, D = -0.045, R = 0.01, K = 101.0;

    EuropeanDigitalCallOption digitalCall(5.0, K);
    EuropeanDigitalPutOption  digitalPut(5.0, K);

    CRRPricer dcPricer(&digitalCall, N, S0, U, D, R);
    CRRPricer dpPricer(&digitalPut, N, S0, U, D, R);

    std::cout << "\n=== Options digitales (CRR) ===" << std::endl;
    std::cout << "Digital call CRR          : " << dcPricer() << std::endl;
    std::cout << "Digital call formule fermee: " << dcPricer(true) << std::endl;
    std::cout << "Digital put  CRR          : " << dpPricer() << std::endl;
    std::cout << "Digital put  formule fermee: " << dpPricer(true) << std::endl;

    // Verification : aucun S(N, i) n'est egal a K ici, donc
    // digital call + digital put = 1 / (1+R)^N
    std::cout << "Call + Put                 : " << dcPricer() + dpPricer() << std::endl;
    std::cout << "1 / (1+R)^N                : " << 1.0 / std::pow(1.0 + R, N) << std::endl;
}

void testBlackScholesDigital()
{
    // Partie II 4.3 : BlackScholesPricer sur les options digitales
    double S0 = 100.0, r = 0.01, sigma = 0.2, T = 1.0, K = 101.0;
    EuropeanDigitalCallOption digitalCall(T, K);
    EuropeanDigitalPutOption  digitalPut(T, K);
    BlackScholesPricer callBS(&digitalCall, S0, r, sigma);
    BlackScholesPricer putBS(&digitalPut, S0, r, sigma);

    std::cout << "\n=== Options digitales (Black-Scholes) ===" << std::endl;
    std::cout << "Digital call prix  : " << callBS() << "  delta : " << callBS.delta() << std::endl;
    std::cout << "Digital put  prix  : " << putBS() << "  delta : " << putBS.delta() << std::endl;
    // Verification : call + put = e^(-rT)
    std::cout << "Call + Put         : " << callBS() + putBS() << std::endl;
    std::cout << "e^(-rT)            : " << std::exp(-r * T) << std::endl;

    // Comparaison avec CRR (approximation Black-Scholes, N grand)
    CRRPricer crrCall(&digitalCall, 2000, S0, r, sigma);
    std::cout << "Digital call CRR N=2000 : " << crrCall() << std::endl;
}
