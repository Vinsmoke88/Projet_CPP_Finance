#ifndef AMERICANOPTION_H
#define AMERICANOPTION_H
 
#include "Option.h"
 
// american option = can be exercised at any time before expiry
class AmericanOption : public Option
{
private:
    double _strike;
 
    // same trick as the european ones, so we don't need a public getter for the strike
    friend class AmericanCallOption;
    friend class AmericanPutOption;
 
public:
    AmericanOption(double expiry, double strike);
 
    bool isAmericanOption() override;
};
 
#endif
 