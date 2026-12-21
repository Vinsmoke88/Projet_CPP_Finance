#ifndef EUROPEANDIGITALCALLOPTION_H
#define EUROPEANDIGITALCALLOPTION_H

#include "EuropeanDigitalOption.h"

class EuropeanDigitalCallOption : public EuropeanDigitalOption
{
    public:
        EuropeanDigitalCallOption(double expiry, double strike);
        // 1 if z >= K, 0 otherwise
        double payoff(double z) const override;
        optionType GetOptionType() const override;
};

#endif
