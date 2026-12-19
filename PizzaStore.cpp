
#include <bits/stdc++.h>
using namespace std;

class PizzaBase {
private:
    unordered_map<string, int> basePrices {
        {"Regular", 50},
        {"Whole Wheat", 75}
    };

public:
    void displayMenu() {
        cout << "Available Pizza Bases:" << endl;

        for (auto& item : basePrices) {
            cout << item.first << "       " << item.second << endl;
        }

        cout << endl << endl;
    }

    double getBasePrice(string baseType) {
        if (basePrices.count(baseType)) {
            return basePrices[baseType];
        }

        throw invalid_argument("Base Type Not Available");
    }
};

class Toppings {
private:
    unordered_map<string, int> toppingPrices {
        {"Mozzarella cheese", 30},
        {"Cheddar cheese", 35},
        {"Spinach", 20},
        {"Corn", 15},
        {"Mushroom", 15},
        {"Chicken", 50},
        {"Pepperoni", 45}
    };

public:
    void displayMenu() {
        cout << "Available Toppings:" << endl;

        for (auto& item : toppingPrices) {
            cout << item.first << "       " << item.second << endl;
        }

        cout << endl << endl;
    }

    double getToppingPrice(string toppingName) {
        if (toppingPrices.count(toppingName)) {
            return toppingPrices[toppingName];
        }

        throw invalid_argument("Invalid Topping Type");
    }
};

class Sauce {
private:
    vector<string> availableSauces = {
        "Marinara sauce",
        "Pesto sauce"
    };

public:
    void displayMenu() {
        cout << "Available Sauces:" << endl;

        for (string& sauceName : availableSauces) {
            cout << sauceName << endl;
        }

        cout << endl << endl;
    }
};

class AddOns {
private:
    unordered_map<string, pair<string, int>> availableAddOns = {
        {"Pepsi", {"Drinks", 17}},
        {"7-up", {"Drinks", 19}},
        {"Coke", {"Drinks", 20}},
        {"Lava cake", {"Dessert", 95}},
        {"Chocolate brownie", {"Dessert", 86}}
    };

public:
    void displayMenu() {
        cout << "Available AddOns:" << endl;
        cout << "If you take AddOns, you'll get 5% Flat Off on the Order"
             << endl;

        for (auto& item : availableAddOns) {
            cout << item.first << "       "
                 << item.second.first << "       "
                 << item.second.second << endl;
        }

        cout << endl << endl;
    }

    double getAddOnPrice(string addOnName) {
        if (availableAddOns.count(addOnName)) {
            return availableAddOns[addOnName].second;
        }

        throw invalid_argument("Invalid AddOn");
    }
};

class Order {
private:
    PizzaBase pizzaBase;
    Toppings toppings;
    AddOns addOns;

    static constexpr double ADD_ON_DISCOUNT = 0.05;

public:
    double calculateTotalBill(
        string selectedBase,
        vector<string>& selectedToppings,
        bool hasAddOns,
        vector<string>& selectedAddOns
    ) {
        double totalAmount = 0;

        totalAmount += pizzaBase.getBasePrice(selectedBase);

        for (string& toppingName : selectedToppings) {
            totalAmount += toppings.getToppingPrice(toppingName);
        }

        if (hasAddOns) {
            for (string& addOnName : selectedAddOns) {
                totalAmount += addOns.getAddOnPrice(addOnName);
            }

            if (!selectedAddOns.empty()) {
                totalAmount *= (1 - ADD_ON_DISCOUNT);
            }
        }

        return totalAmount;
    }
};

int main() {
    cout << "          Welcome to My Pizza Store          " << endl;
    cout << "\nMenu:\n" << endl;

    PizzaBase pizzaBase;
    Toppings toppings;
    Sauce sauce;
    AddOns addOns;

    pizzaBase.displayMenu();
    toppings.displayMenu();
    sauce.displayMenu();
    addOns.displayMenu();

    // Select pizza base
    cout << "Please select your Pizza Base: ";

    string selectedBase;
    getline(cin, selectedBase);

    // Select toppings
    cout << "\nPlease select your toppings (Enter 'done' to finish):\n";

    vector<string> selectedToppings;
    string toppingName;

    while (getline(cin, toppingName)) {
        if (toppingName == "done") {
            break;
        }

        selectedToppings.push_back(toppingName);
    }

    // Select sauce
    cout << "\nPlease select your sauce: ";

    string selectedSauce;
    getline(cin, selectedSauce);

    // Select add-ons
    cout << "\nDo you want drinks or desserts? "
         << "(Enter 1 for Yes and 0 for No): ";

    bool hasAddOns;
    cin >> hasAddOns;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    vector<string> selectedAddOns;

    if (hasAddOns) {
        string addOnName;

        cout << "\nPlease select your AddOns "
             << "(Enter 'done' to finish):\n";

        while (getline(cin, addOnName)) {
            if (addOnName == "done") {
                break;
            }

            selectedAddOns.push_back(addOnName);
        }
    }

    // Checkout
    cout << "\n          Checkout          \n" << endl;

    Order order;

    double totalAmount = order.calculateTotalBill(
        selectedBase,
        selectedToppings,
        hasAddOns,
        selectedAddOns
    );

    cout << fixed << setprecision(2);
    cout << "Total Amount to be paid: Rs. " << totalAmount << endl;

    return 0;
}
