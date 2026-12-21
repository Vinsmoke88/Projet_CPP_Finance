#ifndef AMERICANPUTOPTION_H
#define AMERICANPUTOPTION_H

#include "AmericanOption.h"

class AmericanPutOption : public AmericanOption
{
public:
    AmericanPutOption(double expiry, double strike);

    // max(K - z, 0)
    double payoff(double z) const override;
};

#endif
