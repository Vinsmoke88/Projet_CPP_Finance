#include "AsianCallOption.h"

AsianCallOption::AsianCallOption(const std::vector<double>& timeSteps, double strike) : AsianOption(timeSteps), _strike(strike) {

}

double AsianCallOption::payoff(double z) const {
    if (z >= _strike) {
        return z - _strike;
    }
    else {
        return 0.0;
    }
}