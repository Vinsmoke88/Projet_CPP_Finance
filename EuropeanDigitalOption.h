#ifndef EUROPEANDIGITALOPTION_H
#define EUROPEANDIGITALOPTION_H

#include "Option.h"
#include "EuropeanVanillaOption.h"

class EuropeanDigitalOption : public Option
{
    private:
        double _strike;

        friend class EuropeanDigitalCallOption;
        friend class EuropeanDigitalPutOption;
        friend class BlackScholesPricer;

    public:
        EuropeanDigitalOption(double expiry, double strike);

        virtual optionType GetOptionType() const = 0;
};

#endif
