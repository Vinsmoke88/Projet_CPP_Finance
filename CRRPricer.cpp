#include "CRRPricer.h"
#include <cmath>
#include <stdexcept>
#include <algorithm>
 
CRRPricer::CRRPricer(Option* option, int depth, double asset_price, double up, double down, double interest_rate)
    : _option(option), _depth(depth), _S0(asset_price), _U(up), _D(down), _R(interest_rate), _computed(false)
{
    if (_option == nullptr)
        throw std::invalid_argument("CRRPricer : null option");
 
    // part 3 : the tree can't handle path dependent options
    if (_option->isAsianOption())
        throw std::invalid_argument("CRRPricer : asian options are not supported");
 
    // no arbitrage <=> D < R < U (so 0 < q < 1)
    if (!(_D < _R && _R < _U))
        throw std::invalid_argument("CRRPricer : arbitrage possible, we need D < R < U");
 
    _q = (_R - _D) / (_U - _D);
    _tree.setDepth(_depth);
    _exercise.setDepth(_depth);   // part 4
}
 
// part 4 : we compute U, D, R and then call the first constructor
// so the checks (arbitrage, null option...) are only written once
CRRPricer::CRRPricer(Option* option, int depth, double asset_price, double r, double volatility)
    : CRRPricer(option, depth, asset_price,
                bsUp(option, depth, r, volatility),
                bsDown(option, depth, r, volatility),
                bsRate(option, depth, r))
{
}
 
double CRRPricer::bsUp(Option* option, int depth, double r, double sigma)
{
    // we need these checks here because we use option and depth before the first constructor is called
    if (option == nullptr)
        throw std::invalid_argument("CRRPricer : null option");
    if (depth <= 0)
        throw std::invalid_argument("CRRPricer : depth must be > 0");
    double h = option->getExpiry() / depth;
    return std::exp((r + 0.5 * sigma * sigma) * h + sigma * std::sqrt(h)) - 1.0;
}
 
double CRRPricer::bsDown(Option* option, int depth, double r, double sigma)
{
    if (option == nullptr)
        throw std::invalid_argument("CRRPricer : null option");
    if (depth <= 0)
        throw std::invalid_argument("CRRPricer : depth must be > 0");
    double h = option->getExpiry() / depth;
    return std::exp((r + 0.5 * sigma * sigma) * h - sigma * std::sqrt(h)) - 1.0;
}
 
double CRRPricer::bsRate(Option* option, int depth, double r)
{
    if (option == nullptr)
        throw std::invalid_argument("CRRPricer : null option");
    if (depth <= 0)
        throw std::invalid_argument("CRRPricer : depth must be > 0");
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
 
    // 1) at maturity N : H(N,i) = h(S(N,i)), same as the european option
    //    the continuation value is 0 at N so intrinsic >= continuation is always true for american
    for (int i = 0; i <= _depth; i++)
    {
        _tree.setNode(_depth, i, _option->payoff(assetPrice(_depth, i)));
        _exercise.setNode(_depth, i, american);
    }
 
    // 2) go back in time
    //    continuation = [q H(n+1,i+1) + (1-q) H(n+1,i)] / (1+R)
    //    european : H(n,i) = continuation
    //    american : H(n,i) = max(continuation, intrinsic), and we exercise if intrinsic >= continuation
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
                _exercise.setNode(n, i, false);   // never exercised early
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
        // the formula only works for european options
        if (_option->isAmericanOption())
            throw std::logic_error("CRRPricer : closed form is not valid for an american option");
 
        // H(0,0) = 1/(1+R)^N * sum_i C(N,i) q^i (1-q)^(N-i) h(S(N,i))
        double sum = 0.0;
        double binom = 1.0;  // C(N,0) = 1
        for (int i = 0; i <= _depth; i++)
        {
            sum += binom * std::pow(_q, i) * std::pow(1 - _q, _depth - i) * _option->payoff(assetPrice(_depth, i));
            binom = binom * (_depth - i) / (i + 1);  // C(N,i+1) = C(N,i) * (N-i)/(i+1), so no factorials
        }
        return sum / std::pow(1 + _R, _depth);
    }
 
    if (!_computed)
        compute();
    return _tree.getNode(0, 0);
}
 