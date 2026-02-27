#include <iostream>
#include <string>
#include <stdexcept>

double calculatePrice(const std::string &transport, double baseFare)
{
    if (transport == "bus")
    {
        return baseFare;
    }
    else if (transport == "train")
    {
        return baseFare * 1.2;
    }
    else if (transport == "plane")
    {
        return baseFare * 3.0;
    }
    else
    {
        throw std::runtime_error("Unknown transport method");
    }
}

int main()
{
        double baseFare = 100.0;

        double finalPrice = calculatePrice("bus", baseFare);
        std::cout << finalPrice << std::endl;
        finalPrice = calculatePrice("train", baseFare);
        std::cout << finalPrice << std::endl;
        finalPrice = calculatePrice("plane",    baseFare);      
        std::cout << finalPrice << std::endl;

    return 0;
}