#include "BlackScholesMCPricer.h"
#include "MT.h"
#include "AsianOption.h"
#include <cmath>
#include <stdexcept>

BlackScholesMCPricer::BlackScholesMCPricer(Option* option, double initial_price, double interest_rate, double volatility)
    : _option(option), _initial_price(initial_price),
      _interest_rate(interest_rate), _volatility(volatility),
      _nbPaths(0), _mean(0.0), _m2(0.0) {}

int BlackScholesMCPricer::getNbPaths() const {
    return _nbPaths;
}

void BlackScholesMCPricer::generate(int nb_paths) {
    // Simulation dates: {T} for a European option, t_1..t_m for an Asian one
    std::vector<double> times;
    if (_option->isAsianOption()) {
        // Valid cast: isAsianOption() guarantees the object is an AsianOption
        times = static_cast<AsianOption*>(_option)->getTimeSteps();
    } else {
        times.push_back(_option->getExpiry());
    }

    const double T = _option->getExpiry();
    const double discount = std::exp(-_interest_rate * T);
    const double drift = _interest_rate - 0.5 * _volatility * _volatility;

    std::vector<double> path(times.size());

    for (int i = 0; i < nb_paths; ++i) {
        // One path: S_tk = S_t(k-1) * exp((r - sigma^2/2) dt + sigma sqrt(dt) Z)
        double s = _initial_price;
        double tPrev = 0.0;
        for (size_t k = 0; k < times.size(); ++k) {
            double dt = times[k] - tPrev;
            s *= std::exp(drift * dt + _volatility * std::sqrt(dt) * MT::rand_norm());
            path[k] = s;
            tPrev = times[k];
        }

        double x = discount * _option->payoffPath(path);

        ++_nbPaths;
        double delta = x - _mean;
        _mean += delta / _nbPaths;
        _m2 += delta * (x - _mean);
    }
}

double BlackScholesMCPricer::operator()() const {
    if (_nbPaths == 0) {
        throw std::runtime_error("No path generated: estimate is undefined");
    }
    return _mean;
}

std::vector<double> BlackScholesMCPricer::confidenceInterval() const {
    if (_nbPaths < 2) {
        throw std::runtime_error("At least 2 paths are needed for a confidence interval");
    }

    // 95% CI: mean +/- 1.96 * standard deviation / sqrt(n)
    double variance = _m2 / (_nbPaths - 1);
    double half = 1.96 * std::sqrt(variance / _nbPaths);
    return { _mean - half, _mean + half };
}