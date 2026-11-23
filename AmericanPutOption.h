#ifndef AMERICANPUTOPTION_H
#define AMERICANPUTOPTION_H

#include "AmericanOption.h"

class AmericanPutOption : public AmericanOption{
public:

    AmericanPutOption(double expiry, double strike);

    double payoff(double asset_price) override;
};

#endif