#include "AsianOption.h"
#include <cstddef>

// The expiry T is the last date t_m
AsianOption::AsianOption(const std::vector<double>& timeSteps) : Option(timeSteps.back()), _timeSteps(timeSteps) {

}

const std::vector<double>& AsianOption::getTimeSteps() const {
    return _timeSteps;
}

double AsianOption::payoffPath(const std::vector<double>& path) const {
    // Arithmetic mean of the S_tk
    double sum = 0.0;
    for (size_t k = 0; k < path.size(); k++) {
        sum += path[k];
    }
    return payoff(sum / path.size());
}

bool AsianOption::isAsianOption() const {
    return true;
}