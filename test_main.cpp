// Fichier de tests (contient un main) : a ne PAS mettre dans le zip rendu.
#include <iostream>

// Fonctions de test definies dans CRR_Pricer.cpp
void testBinaryTree();
void testCRR();
void testDigital();
void testBlackScholesDigital();

int main() {
    testBinaryTree();
    testCRR();
    testDigital();
    testBlackScholesDigital();
    return 0;
}
