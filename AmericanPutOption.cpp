#include "AmericanPutOption.h"

AmericanPutOption::AmericanPutOption(double expiry, double strike)
    : AmericanOption(expiry, strike)
{

}

double AmericanCallOption::payoff(double asset_price) {
    return std::max(strike - asset_price, 0.0);
}