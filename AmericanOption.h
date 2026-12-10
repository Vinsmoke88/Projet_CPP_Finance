#ifndef AMERICANOPTION_H
#define AMERICANOPTION_H

#include "Option.h"

class AmericanOption : public Option
{
private:
    double _strike;

    friend class AmericanCallOption;
    friend class AmericanPutOption;

public:
    AmericanOption(double expiry, double strike);

    bool isAmericanOption() override;
};

#endif
