#ifndef EUROPEANDIGITALPUTOPTION_H
#define EUROPEANDIGITALPUTOPTION_H

#include "EuropeanDigitalOption.h"

class EuropeanDigitalPutOption : public EuropeanDigitalOption
{
    public:
        EuropeanDigitalPutOption(double expiry, double strike);
        // 1 if z <= K, 0 otherwise
        double payoff(double z) const override;
        optionType GetOptionType() const override;
};

#endif
