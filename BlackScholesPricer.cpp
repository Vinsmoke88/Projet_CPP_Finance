
#include "BlackScholesPricer.h"
#include <cmath>
#include <stdexcept>

// Constructeur
BlackScholesPricer::BlackScholesPricer(
    EuropeanVanillaOption* option,
    double asset_price,
    double interest_rate,
    double volatility
)
    : _option(option),
      _asset_price(asset_price),
      _interest_rate(interest_rate),
      _volatility(volatility)
{
    if (option == nullptr || asset_price <= 0 || volatility < 0) {
        throw std::invalid_argument("Invalid Black-Scholes parameters");
    }
}

// Prix de l'option
double BlackScholesPricer::operator()() const {

    double S = _asset_price;
    double K = _option->_strike;
    double T = _option->getExpiry();
    double r = _interest_rate;
    double sigma = _volatility;

    if (T == 0) {
        return _option->payoff(S);
    }

    if (sigma == 0) {
        return std::exp(-r * T) *
               _option->payoff(S * std::exp(r * T));
    }

    if (K == 0) {
        if (_option->GetOptionType() == optionType::call) {
            return S;
        }
        return 0.0;
    }

    double d1 = (std::log(S / K) + (r + 0.5 * sigma * sigma) * T)
                / (sigma * std::sqrt(T));

    double d2 = d1 - sigma * std::sqrt(T);

    double Nd1 = 0.5 * std::erfc(-d1 / std::sqrt(2.0));
    double Nd2 = 0.5 * std::erfc(-d2 / std::sqrt(2.0));

    if (_option->GetOptionType() == optionType::call) {
        return S * Nd1 - K * std::exp(-r * T) * Nd2;
    }
    else {
        return K * std::exp(-r * T) * (1.0 - Nd2)
               - S * (1.0 - Nd1);
    }
}

// Delta de l'option
double BlackScholesPricer::delta() const {

    double S = _asset_price;
    double K = _option->_strike;
    double T = _option->getExpiry();
    double r = _interest_rate;
    double sigma = _volatility;

    if (T == 0 || sigma == 0) {
        double forward = S * std::exp(r * T);

        if (_option->GetOptionType() == optionType::call) {
            return forward > K ? 1.0 : (forward < K ? 0.0 : 0.5);
        }
        else {
            return forward < K ? -1.0 : (forward > K ? 0.0 : -0.5);
        }
    }

    if (K == 0) {
        return _option->GetOptionType() == optionType::call ? 1.0 : 0.0;
    }

    double d1 = (std::log(S / K) + (r + 0.5 * sigma * sigma) * T)
                / (sigma * std::sqrt(T));

    double Nd1 = 0.5 * std::erfc(-d1 / std::sqrt(2.0));

    if (_option->GetOptionType() == optionType::call) {
        return Nd1;
    }
    else {
        return Nd1 - 1.0;
    }
}
