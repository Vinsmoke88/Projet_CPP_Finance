#ifndef EUROPEANDIGITALCALLOPTION_H
#define EUROPEANDIGITALCALLOPTION_H

#include "EuropeanDigitalOption.h"

class EuropeanDigitalCallOption : public EuropeanDigitalOption
{
    public:
        EuropeanDigitalCallOption(double expiry, double strike);
        // 1 si z >= K, 0 sinon
        double payoff(double z) const override;
        optionType GetOptionType() const override;
};

#endif
