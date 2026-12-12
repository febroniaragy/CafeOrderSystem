# Cafe Order System: Patterns at a Glance

## Factory Method
Creates the selected drink without putting drink-class creation logic in the cashier screen.

| Class | Role in the pattern | Responsibility |
|---|---|---|
| `DrinkStore` (`core/DrinkFactory.h`) | Creator | Declares `createDrink(price)` and implements `orderDrink(price)`. |
|     `EspressoStore` (`core/DrinkFactory.h`) | Concrete Creator | Creates an `Espresso`. |
|     `LatteStore` (`core/DrinkFactory.h`) | Concrete Creator | Creates a `Latte`. |
|     `TeaStore` (`core/DrinkFactory.h`) | Concrete Creator | Creates a `Tea`. |
|     `SimpleDrinkStore` (`core/DrinkFactory.h`) | Concrete Creator | Creates a `SimpleDrink` for a menu-row drink. |
| `Beverage` (`core/IBeverage.h`) | Product | Abstract product returned to the client. |
|     `Espresso` (`core/Beverages.h`) | Concrete Product | Provides the Espresso description and price. |
|     `Latte` (`core/Beverages.h`) | Concrete Product | Provides the Latte description and price. |
|     `Tea` (`core/Beverages.h`) | Concrete Product | Provides the Tea description and price. |
|     `SimpleDrink` (`core/Beverages.h`) | Concrete Product | Uses the menu-row name and price. |

UI call: `ui/MainForm.h` uses `makeDrink()` through `buildLine()` and `buildExtra()`.

## Decorator
Adds priced extras to drinks at run time without a class for every combination.

| Class | Role in the pattern | Responsibility |
|---|---|---|
| `Beverage` (`core/IBeverage.h`) | Component | Declares the shared drink-and-extra interface. |
|     `Espresso`, `Latte`, `Tea`, `SimpleDrink` (`core/Beverages.h`) | Concrete Component | Provide drinks that can be wrapped. |
| `CondimentDecorator` (`core/BeverageDecorator.h`) | Decorator | Inherits `Beverage` and holds the `BeveragePtr` it wraps. |
|     `MilkDecorator` (`core/AddOns.h`) | Concrete Decorator | Adds Milk to the description and price. |
|     `SugarDecorator` (`core/AddOns.h`) | Concrete Decorator | Adds Sugar to the description and price. |
|     `CaramelDecorator` (`core/AddOns.h`) | Concrete Decorator | Adds Caramel to the description and price. |
|     `ExtraShotDecorator` (`core/AddOns.h`) | Concrete Decorator | Adds Extra Shot to the description and price. |
|     `GenericAddOnDecorator` (`core/AddOns.h`) | Concrete Decorator | Adds a menu-row add-on's name and price. |

UI call: `ui/MainForm.h` uses `decorate()` through `buildLine()` and `buildExtra()`.

## Observer
Updates the order status badge and activity list when an order's status changes.

| Class | Role in the pattern | Responsibility |
|---|---|---|
| `Subject` (`core/Observer.h`) | Subject | Declares observer registration, removal, and notification. |
|     `Order` (`core/Order.h`) | Concrete Subject | Stores order status and notifies observers from `setStatus()`. |
| `Observer` (`core/Observer.h`) | Observer | Declares `update()`. |
|     `StatusBadgeObserver` (`ui/OrderObservers.h`) | Concrete Observer | Updates the order's status badge. |
|     `ActivityListObserver` (`ui/OrderObservers.h`) | Concrete Observer | Adds the status change to the activity list. |

UI call: `ui/MainForm.h` registers observers on the selected order; status changes go through `setStatus()`.
