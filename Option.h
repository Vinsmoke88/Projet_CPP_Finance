
#ifndef OPTION_H
#define OPTION_H
#include <vector>
#include <cmath>

class Option 
{
    private:
    double _expiry;

    public:
        Option(double expiry);

        double getExpiry() const;

        virtual double payoff(double z) const = 0;

        virtual ~Option() = default;

        virtual double payoffPath(const std::vector<double>& path) const;

        virtual bool isAsianOption() const;

        virtual bool isAmericanOption();
};

#endif
