#pragma once
#include <vector>
#include <iostream>

// Arbre binomial "triangulaire" : la ligne n contient n+1 noeuds (i = 0..n).
// C'est un template : T est le type stocke (double pour les prix, bool pour l'exercice anticipe en partie 4).
// Tout le code est dans le .h car le compilateur doit voir le code d'un template la ou il est utilise.
template <typename T>
class BinaryTree
{
private:
    int _depth = 0;                       // N
    std::vector<std::vector<T>> _tree;    // _tree[n][i] = valeur au pas n, noeud i

public:
    // Fixe N et redimensionne : N+1 lignes, la ligne n a n+1 cases
    void setDepth(int depth)
    {
        _depth = depth;
        _tree.resize(_depth + 1);          // ajoute ou supprime des lignes
        for (int n = 0; n <= _depth; n++)
            _tree[n].resize(n + 1);        // ajoute ou supprime des cases dans la ligne n
    }

    void setNode(int n, int i, T value)
    {
        _tree[n][i] = value;
    }

    T getNode(int n, int i)
    {
        return _tree[n][i];
    }

    // Affichage simple : une ligne par pas de temps
    void display()
    {
        for (int n = 0; n <= _depth; n++)
        {
            for (int i = 0; i <= n; i++)
                std::cout << _tree[n][i] << " ";
            std::cout << std::endl;
        }
    }
};
