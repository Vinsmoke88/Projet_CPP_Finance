#ifndef AMERICANOPTION_H
#define AMERICANOPTION_H

#include "Option.h"

class AmericanOption : public Option{

public : 
    virtual bool isAmericanOption() override;

};

#endif