#include <iostream>
#include <memory>

class PricingStrategy
{
public:
    virtual ~PricingStrategy() = default;
    virtual double calculate(double baseFare) const = 0;
};

class BusPricing : public PricingStrategy
{
public:
    double calculate(double baseFare) const override
    {
        return baseFare;
    }
};

class TrainPricing : public PricingStrategy
{
public:
    double calculate(double baseFare) const override
    {
        return baseFare * 1.2;
    }
};

class PlanePricing : public PricingStrategy
{
public:
    double calculate(double baseFare) const override
    {
        return baseFare * 3.0;
    }
};

class TicketPriceCalculator
{
    std::unique_ptr<PricingStrategy> strategy;

public:
    TicketPriceCalculator(std::unique_ptr<PricingStrategy> s)
        : strategy(std::move(s)) {}

    double getPrice(double baseFare) const
    {
        return strategy->calculate(baseFare);
    }

    void setStrategy(std::unique_ptr<PricingStrategy> s)
    {
        strategy = std::move(s);
    }
};

int main() {
    TicketPriceCalculator calc(std::make_unique<BusPricing>());
    std::cout << calc.getPrice(100) << "\n"; // Bus

    calc.setStrategy(std::make_unique<TrainPricing>());
    std::cout << calc.getPrice(100) << "\n"; // Train

    calc.setStrategy(std::make_unique<PlanePricing>());
    std::cout << calc.getPrice(100) << "\n"; // Plane
}