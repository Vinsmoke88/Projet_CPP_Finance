#include "CRRPricer.h"
#include <cmath>
#include <stdexcept>
#include <algorithm>
 
CRRPricer::CRRPricer(Option* option, int depth, double asset_price, double up, double down, double interest_rate)
    : _option(option), _depth(depth), _S0(asset_price), _U(up), _D(down), _R(interest_rate), _computed(false)
{
    if (_option == nullptr)
        throw std::invalid_argument("CRRPricer : option nulle");
 
    // [PARTIE 3] Le CRR ne sait pas pricer une option dependante du chemin
    if (_option->isAsianOption())
        throw std::invalid_argument("CRRPricer : les options asiatiques ne sont pas supportees");
 
    // Absence d'arbitrage <=> D < R < U  (<=> 0 < q < 1)
    if (!(_D < _R && _R < _U))
        throw std::invalid_argument("CRRPricer : arbitrage possible, il faut D < R < U");
 
    _q = (_R - _D) / (_U - _D);
    _tree.setDepth(_depth);
    _exercise.setDepth(_depth);   // [PARTIE 4]
}
 
// [PARTIE 4] Constructeur "Black-Scholes" : on delegue au constructeur principal
// apres avoir calcule U, D, R (h = T/N). Les verifications (arbitrage, option nulle...) restent dans le principal.
CRRPricer::CRRPricer(Option* option, int depth, double asset_price, double r, double volatility)
    : CRRPricer(option, depth, asset_price,
                bsUp(option, depth, r, volatility),
                bsDown(option, depth, r, volatility),
                bsRate(option, depth, r))
{
}
 
double CRRPricer::bsUp(Option* option, int depth, double r, double sigma)
{
    if (option == nullptr)
        throw std::invalid_argument("CRRPricer : option nulle");
    if (depth <= 0)
        throw std::invalid_argument("CRRPricer : depth doit etre > 0");
    double h = option->getExpiry() / depth;
    return std::exp((r + 0.5 * sigma * sigma) * h + sigma * std::sqrt(h)) - 1.0;
}
 
double CRRPricer::bsDown(Option* option, int depth, double r, double sigma)
{
    if (option == nullptr)
        throw std::invalid_argument("CRRPricer : option nulle");
    if (depth <= 0)
        throw std::invalid_argument("CRRPricer : depth doit etre > 0");
    double h = option->getExpiry() / depth;
    return std::exp((r + 0.5 * sigma * sigma) * h - sigma * std::sqrt(h)) - 1.0;
}
 
double CRRPricer::bsRate(Option* option, int depth, double r)
{
    if (option == nullptr)
        throw std::invalid_argument("CRRPricer : option nulle");
    if (depth <= 0)
        throw std::invalid_argument("CRRPricer : depth doit etre > 0");
    double h = option->getExpiry() / depth;
    return std::exp(r * h) - 1.0;
}
 
double CRRPricer::assetPrice(int n, int i)
{
    return _S0 * std::pow(1 + _U, i) * std::pow(1 + _D, n - i);
}
 
void CRRPricer::compute()
{
    const bool american = _option->isAmericanOption();
 
    // 1) A l'echeance N : H(N,i) = h(S(N,i)), meme valeur que pour la contrepartie europeenne
    //    Exercice a l'echeance : la valeur de continuation est nulle, donc intrinseque >= continuation
    for (int i = 0; i <= _depth; i++)
    {
        _tree.setNode(_depth, i, _option->payoff(assetPrice(_depth, i)));
        _exercise.setNode(_depth, i, american);
    }
 
    // 2) On remonte :
    //    continuation = [q H(n+1,i+1) + (1-q) H(n+1,i)] / (1+R)
    //    europeenne : H(n,i) = continuation
    //    americaine : H(n,i) = max(continuation, intrinseque), exercice si intrinseque >= continuation
    for (int n = _depth - 1; n >= 0; n--)
    {
        for (int i = 0; i <= n; i++)
        {
            double continuation = (_q * _tree.getNode(n + 1, i + 1) + (1 - _q) * _tree.getNode(n + 1, i)) / (1 + _R);
 
            if (american)
            {
                double intrinsic = _option->payoff(assetPrice(n, i));
                _tree.setNode(n, i, std::max(continuation, intrinsic));
                _exercise.setNode(n, i, intrinsic >= continuation);
            }
            else
            {
                _tree.setNode(n, i, continuation);
                _exercise.setNode(n, i, false);
            }
        }
    }
    _computed = true;
}
 
double CRRPricer::get(int n, int i)
{
    if (!_computed)
        compute();
    return _tree.getNode(n, i);
}
 
bool CRRPricer::getExercise(int n, int i)
{
    if (!_computed)
        compute();
    return _exercise.getNode(n, i);
}
 
double CRRPricer::operator()(bool closed_form)
{
    if (closed_form)
    {
        // La formule fermee n'est valable que pour une option europeenne
        if (_option->isAmericanOption())
            throw std::logic_error("CRRPricer : formule fermee non valable pour une option americaine");
 
        // H(0,0) = 1/(1+R)^N * somme_i C(N,i) q^i (1-q)^(N-i) h(S(N,i))
        double sum = 0.0;
        double binom = 1.0;  // C(N,0) = 1
        for (int i = 0; i <= _depth; i++)
        {
            sum += binom * std::pow(_q, i) * std::pow(1 - _q, _depth - i) * _option->payoff(assetPrice(_depth, i));
            binom = binom * (_depth - i) / (i + 1);  // C(N,i+1) = C(N,i) * (N-i)/(i+1) : evite de calculer N!
        }
        return sum / std::pow(1 + _R, _depth);
    }
 
    if (!_computed)
        compute();
    return _tree.getNode(0, 0);
}
 