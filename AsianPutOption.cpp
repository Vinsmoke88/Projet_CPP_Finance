#include "AsianPutOption.h"

AsianPutOption::AsianPutOption(const std::vector<double> timeSteps, double strike) : AsianOption(timeSteps), _strike(strike) {

}

double AsianPutOption::payoff(double z) const {
    if (_strike >= z) {
        return _strike - z;
    }
    else {
        return 0.0;
    }
}