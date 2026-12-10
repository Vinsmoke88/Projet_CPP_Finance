#include "AmericanCallOption.h"
#include <algorithm>

AmericanCallOption::AmericanCallOption(double expiry, double strike)
    : AmericanOption(expiry, strike)
{
}

double AmericanCallOption::payoff(double z) const
{
    return std::max(z - _strike, 0.0);
}
