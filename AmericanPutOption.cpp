#include "AmericanPutOption.h"
#include <algorithm>

AmericanPutOption::AmericanPutOption(double expiry, double strike)
    : AmericanOption(expiry, strike)
{
}

double AmericanPutOption::payoff(double z) const
{
    return std::max(_strike - z, 0.0);
}
