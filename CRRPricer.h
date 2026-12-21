#pragma once
#include "Option.h"
#include "BinaryTree.h"
 
class CRRPricer
{
private:
    Option* _option;
    int _depth;
    double _S0;
    double _U;
    double _D;
    double _R;
    double _q;
    bool _computed;
    BinaryTree<double> _tree;
    BinaryTree<bool> _exercise;
 
    double assetPrice(int n, int i);
 
    static double bsUp(Option* option, int depth, double r, double sigma);
    static double bsDown(Option* option, int depth, double r, double sigma);
    static double bsRate(Option* option, int depth, double r);
 
public:
    CRRPricer(Option* option, int depth, double asset_price, double up, double down, double interest_rate);
 
    CRRPricer(Option* option, int depth, double asset_price, double r, double volatility);
 
    void compute();
    double get(int n, int i);
    bool getExercise(int n, int i);
    double operator()(bool closed_form = false);
};
 