#pragma once
#include <memory>
#include <string>
#include "Money.h"
using namespace std;

// Decorator pattern: Component (Beverage)
//The abstract parent of every drink and of every add-on that wraps a drink.
//  an inherited description, getDescription() and cost()
class Beverage
{
public:
    Beverage() { description = "Unknown Beverage"; }

    virtual string getDescription() { return description; }

    virtual Money cost() = 0;

    virtual ~Beverage() = default;

    string description;
};

using BeveragePtr = shared_ptr<Beverage>;
