
#ifndef OPTION_H
#define OPTION_H

class Option 
{
    private:
    double _expiry;

    public:
        Option(double expiry);

        double getExpiry() const;

        virtual double payoff(double z) const = 0;

        virtual ~Option() = default;
};

#endif
