#include "CRRPricer.h"
#include <cmath>
#include <stdexcept>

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
}

double CRRPricer::assetPrice(int n, int i)
{
    return _S0 * std::pow(1 + _U, i) * std::pow(1 + _D, n - i);
}

void CRRPricer::compute()
{
    // 1) A l'echeance N : H(N,i) = h(S(N,i))
    for (int i = 0; i <= _depth; i++)
        _tree.setNode(_depth, i, _option->payoff(assetPrice(_depth, i)));

    // 2) On remonte : H(n,i) = [q H(n+1,i+1) + (1-q) H(n+1,i)] / (1+R)
    for (int n = _depth - 1; n >= 0; n--)
    {
        for (int i = 0; i <= n; i++)
        {
            double value = (_q * _tree.getNode(n + 1, i + 1) + (1 - _q) * _tree.getNode(n + 1, i)) / (1 + _R);
            _tree.setNode(n, i, value);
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

double CRRPricer::operator()(bool closed_form)
{
    if (closed_form)
    {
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
