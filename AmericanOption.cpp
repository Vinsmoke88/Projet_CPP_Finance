#include "AmericanOption.h"
#include <stdexcept>
 
AmericanOption::AmericanOption(double expiry, double strike) : Option(expiry), _strike(strike)
{
    // expiry and strike can't be negative
    if (expiry < 0 || strike < 0)
        throw std::invalid_argument("Expiry and strike must be non-negative");
}
 
bool AmericanOption::isAmericanOption()
{
    return true;
}
 