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
    BinaryTree<double> _tree;     // H(n,i)
    BinaryTree<bool> _exercise;   // [PARTIE 4] politique d'exercice anticipe
 
    double assetPrice(int n, int i);   // S(n,i) = S0 (1+U)^i (1+D)^(n-i)
 
    // [PARTIE 4] parametres de l'approximation de Black-Scholes (section 8 du sujet)
    // h = T/N, U = e^{(r+s^2/2)h + s sqrt(h)} - 1, D = e^{(r+s^2/2)h - s sqrt(h)} - 1, R = e^{rh} - 1
    static double bsUp(Option* option, int depth, double r, double sigma);
    static double bsDown(Option* option, int depth, double r, double sigma);
    static double bsRate(Option* option, int depth, double r);
 
public:
    CRRPricer(Option* option, int depth, double asset_price, double up, double down, double interest_rate);
 
    // [PARTIE 4] initialise U, D et R a partir des parametres Black-Scholes
    CRRPricer(Option* option, int depth, double asset_price, double r, double volatility);
 
    void compute();                              // procedure CRR (recurrence a rebours)
    double get(int n, int i);                    // H(n,i)
    bool getExercise(int n, int i);              // [PARTIE 4] true si exercice optimal en (n,i)
    double operator()(bool closed_form = false); // H(0,0) = prix de l'option
};
 