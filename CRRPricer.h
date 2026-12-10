#pragma once
#include "Option.h"
#include "BinaryTree.h"

class CRRPricer
{
private:
    Option* _option;
    int _depth;            // N
    double _S0;            // prix initial du sous-jacent
    double _U;             // facteur de hausse : S -> S(1+U)
    double _D;             // facteur de baisse : S -> S(1+D)
    double _R;             // taux sans risque par pas
    double _q;             // probabilite risque-neutre (R-D)/(U-D)
    bool _computed;        // true quand compute() a deja rempli l'arbre
    BinaryTree<double> _tree;  // H(n,i)

    double assetPrice(int n, int i);   // S(n,i) = S0 (1+U)^i (1+D)^(n-i)



public:
    CRRPricer(Option* option, int depth, double asset_price, double up, double down, double interest_rate);

    CRRPricer(Option* option, int depth, double asset_price, double r, double volatility);

    void compute();                              // procedure CRR (recurrence a rebours)
    double get(int n, int i);                    // H(n,i)
    double operator()(bool closed_form = false); // H(0,0) = prix de l'option
};
