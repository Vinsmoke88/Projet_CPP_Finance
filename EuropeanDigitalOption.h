#ifndef EUROPEANDIGITALOPTION_H
#define EUROPEANDIGITALOPTION_H

#include "Option.h"
#include "EuropeanVanillaOption.h"   // pour l'enum global optionType (call, put)

class EuropeanDigitalOption : public Option
{
    private:
        double _strike;

        // Meme choix que EuropeanVanillaOption : les classes filles et le pricer lisent _strike via friend
        friend class EuropeanDigitalCallOption;
        friend class EuropeanDigitalPutOption;
        friend class BlackScholesPricer;

    public:
        EuropeanDigitalOption(double expiry, double strike);

        virtual optionType GetOptionType() const = 0;
};

#endif
