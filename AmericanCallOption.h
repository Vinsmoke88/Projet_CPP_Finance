#ifndef AMERICANCALLOPTION_H
#define AMERICANCALLOPTION_H
 
#include "AmericanOption.h"
 
class AmericanCallOption : public AmericanOption
{
public:
    AmericanCallOption(double expiry, double strike);
 
    // max(z - K, 0)
    double payoff(double z) const override;
};
 
#endif
 