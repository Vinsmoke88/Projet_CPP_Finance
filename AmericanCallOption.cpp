#include "AmericanCallOption.h"

AmericanCallOption::AmericanCallOption(double expiry, double strike)
    : AmericanOption(expiry, strike)
{

}

double AmericanCallOption::payoff(double asset_price) {
    return std::max(asset_price - strike, 0.0);
}