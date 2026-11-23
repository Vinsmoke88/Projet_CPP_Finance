
#ifndef BLACKSCHOLESPRICER_H
#define BLACKSCHOLESPRICER_H

#include "EuropeanVanillaOption.h"
#include "EuropeanDigitalOption.h"

class BlackScholesPricer
{
    private:
        EuropeanVanillaOption* _option;          // non nul si option vanille
        EuropeanDigitalOption* _digitalOption;   // [PARTIE 2] non nul si option digitale
        double _asset_price;
        double _interest_rate;
        double _volatility;

        double digitalPrice() const;   // [PARTIE 2] prix BS d'une digitale
        double digitalDelta() const;   // [PARTIE 2] delta BS d'une digitale

    public:
        BlackScholesPricer(
            EuropeanVanillaOption* option,
            double asset_price,
            double interest_rate,
            double volatility
        );

        // [PARTIE 2] surcharge du constructeur pour les options digitales
        BlackScholesPricer(
            EuropeanDigitalOption* option,
            double asset_price,
            double interest_rate,
            double volatility
        );

        double operator()() const;

        double delta() const;
};

#endif
