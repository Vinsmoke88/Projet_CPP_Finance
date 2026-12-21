#pragma once
#include "Option.h"
#include "BinaryTree.h"
 
class CRRPricer
{
private:
    Option* _option;
    int _depth;            // N
    double _S0;            // initial price
    double _U;             // up factor : S -> S(1+U)
    double _D;             // down factor : S -> S(1+D)
    double _R;             // risk free rate per step
    double _q;             // risk neutral probability (R-D)/(U-D)
    bool _computed;        // true once compute() has filled the trees
    BinaryTree<double> _tree;     // H(n,i)
    BinaryTree<bool> _exercise;   // part 4 : true if we exercise at node (n,i)
 
    double assetPrice(int n, int i);   // S(n,i) = S0 (1+U)^i (1+D)^(n-i)
 
    // part 4 : parameters of the BS approximation (section 8 of the subject), with h = T/N
    // U = exp((r + sigma^2/2) h + sigma sqrt(h)) - 1
    // D = exp((r + sigma^2/2) h - sigma sqrt(h)) - 1
    // R = exp(r h) - 1
    static double bsUp(Option* option, int depth, double r, double sigma);
    static double bsDown(Option* option, int depth, double r, double sigma);
    static double bsRate(Option* option, int depth, double r);
 
public:
    CRRPricer(Option* option, int depth, double asset_price, double up, double down, double interest_rate);
 
    // part 4 : same thing but U, D, R are computed from r and sigma
    CRRPricer(Option* option, int depth, double asset_price, double r, double volatility);
 
    void compute();                              // backward procedure
    double get(int n, int i);                    // H(n,i)
    bool getExercise(int n, int i);              // part 4 : exercise at (n,i) ?
    double operator()(bool closed_form = false); // H(0,0) = price of the option
};
 