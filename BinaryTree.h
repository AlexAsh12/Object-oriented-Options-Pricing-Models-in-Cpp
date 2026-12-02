#ifndef BINARYTREE_H
#define BINARYTREE_H

#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <stdexcept>
#include <algorithm>

// Arbre binomial "recombinant" : a l'etape n il y a n+1 noeuds (i = 0..n).
// _tree[n][i] stocke la valeur du noeud (n, i).
template <typename T>
class BinaryTree {
private:
    int _depth;                          // N
    std::vector<std::vector<T>> _tree;   // N+1 lignes, la ligne n a n+1 cases

    void checkIndices(int n, int i) const {
        if (n < 0 || n > _depth || i < 0 || i > n)
            throw std::out_of_range("BinaryTree : indices (n, i) hors de l'arbre");
    }

    static std::string toString(const T& value) {
        std::ostringstream oss;
        oss << value;
        return oss.str();
    }

public:
    BinaryTree() : _depth(0), _tree(1, std::vector<T>(1)) {}
    // Change N et redimensionne _tree.
    // resize garde les valeurs deja presentes, met T() dans les nouvelles cases
    // et libere les lignes en trop quand on diminue la profondeur.
    void setDepth(int depth) {
        if (depth < 0)
            throw std::invalid_argument("BinaryTree : la profondeur doit etre >= 0");
        _depth = depth;
        _tree.resize(_depth + 1);
        for (int n = 0; n <= _depth; ++n)
            _tree[n].resize(n + 1);
        _tree.shrink_to_fit();
    }

    void setNode(int n, int i, T value) {
        checkIndices(n, i);
        _tree[n][i] = value;
    }

    // Renvoie par valeur (et pas par reference) pour que BinaryTree<bool>
    // fonctionne aussi : std::vector<bool> ne donne pas de vraie reference bool&.
    T getNode(int n, int i) const {
        checkIndices(n, i);
        return _tree[n][i];
    }

    void display() const {
        // 1) Affichage simple : une ligne par etape n
        for (int n = 0; n <= _depth; ++n) {
            for (int i = 0; i <= n; ++i)
                std::cout << _tree[n][i] << (i < n ? " " : "");
            std::cout << std::endl;
        }
        std::cout << std::endl;

        // 2) Affichage en forme d'arbre avec les branches / et \.
        // Largeur d'une case = plus longue valeur affichee.
        std::size_t w = 1;
        for (int n = 0; n <= _depth; ++n)
            for (int i = 0; i <= n; ++i)
                w = std::max(w, toString(_tree[n][i]).size());
        if (w % 2 == 0) ++w;              // largeur impaire : centre bien defini
        const std::size_t h = std::max<std::size_t>(2, w); // demi-ecart entre 2 noeuds
        const std::size_t width = 2 * h * _depth + w;

        for (int n = 0; n <= _depth; ++n) {
            std::string line(width, ' ');
            for (int i = 0; i <= n; ++i) {
                std::size_t center = (_depth - n + 2 * i) * h + w / 2;
                std::string s = toString(_tree[n][i]);
                std::size_t start = center - s.size() / 2;
                line.replace(start, s.size(), s);
            }
            std::cout << line.erase(line.find_last_not_of(' ') + 1) << std::endl;

            if (n < _depth) {             // branches vers l'etape n+1
                std::string branches(width, ' ');
                for (int i = 0; i <= n; ++i) {
                    std::size_t center = (_depth - n + 2 * i) * h + w / 2;
                    branches[center - (h + 1) / 2] = '/';
                    branches[center + (h + 1) / 2] = '\\';
                }
                std::cout << branches.erase(branches.find_last_not_of(' ') + 1) << std::endl;
            }
        }
    }
};

#endif
