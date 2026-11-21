
#ifndef EUROPEANVANILLAOPTION_H
#define EUROPEANVANILLAOPTION_H

#include "Option.h"

enum class optionType 
{
    call, put
};

class EuropeanVanillaOption : public Option 
{
    private:
        double _strike;

        friend class PutOption;
        friend class CallOption;
        friend class BlackScholesPricer;

    public:
        EuropeanVanillaOption(double expiry, double strike);

        virtual optionType GetOptionType() const = 0;
};

#endif
