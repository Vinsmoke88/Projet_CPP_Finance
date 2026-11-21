#ifndef CALLOPTION_H
#define CALLOPTION_H

#include "EuropeanVanillaOption.h"

class CallOption : public EuropeanVanillaOption 
{
public:

    // Constructeur avec expiry et strike
    CallOption (double expiry, double strike);
    // Méthode payoff(double z)
    double payoff(double z) const override;
    // Méthode GetOptionType()
    optionType GetOptionType() const override;
};

#endif
