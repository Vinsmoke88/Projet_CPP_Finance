
#ifndef PUTOPTION_H
#define PUTOPTION_H

#include "EuropeanVanillaOption.h"

class PutOption : public EuropeanVanillaOption 
{
    public:

        // Constructeur avec expiry et strike
        PutOption (double expiry, double strike);
        // Méthode payoff(double z)
        double payoff(double z) const override;
        // Méthode GetOptionType()
        optionType GetOptionType() const override;
};

#endif 
