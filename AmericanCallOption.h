#ifndef AMERICANCALLOPTION_H
#define AMERICANCALLOPTION_H

#include "AmericanOption.h"

class AmericanCallOption : public AmericanOption{
public:

    AmericanCallOption(double expiry, double strike);

    double payoff(double asset_price) override;
};

#endif