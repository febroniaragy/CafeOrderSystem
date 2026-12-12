#pragma once
#include "IBeverage.h"
using namespace std;

//Decorator pattern: abstract Decorator (CondimentDecorator)
//IS-A Beverage: it inherits from the component.
//HAS-A Beverage: it holds the drink it wraps in the member called beverage,
//getDescription() stays abstract, so every concrete decorator adds its own text.
class CondimentDecorator : public Beverage
{
public:
    explicit CondimentDecorator(BeveragePtr bev)
    {
        beverage = bev;
    }

    virtual string getDescription() = 0;

protected:
    BeveragePtr beverage;
};
