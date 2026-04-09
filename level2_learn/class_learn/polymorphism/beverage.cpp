#include <iostream>
#include <string>
using namespace std;

/*
 * ==========================================
 * Beverage Making Demo (Polymorphism)
 * ==========================================
 *
 * Process flow:
 * 1. Boil water
 * 2. Brew
 * 3. Pour
 * 4. Add ingredients
 */

class Beverage {
public:
    Beverage(const string& n) : name(n) {}
    virtual ~Beverage() {}

    // Template method: fixed order of steps
    void make() {
        boilWater();
        brew();
        pour();
        addIngredient();
        cout << "[Done] " << name << " is ready!" << endl;
    }

    // Step 1: Boil water (common for all)
    void boilWater() {
        cout << "[Step 1] Boiling water..." << endl;
    }

    // Step 2: Brew (different for each)
    virtual void brew() = 0;

    // Step 3: Pour (common)
    void pour() {
        cout << "[Step 3] Pouring into cup..." << endl;
    }

    // Step 4: Add ingredient (different for each)
    virtual void addIngredient() = 0;

    string getName() const { return name; }

protected:
    string name;
};


class Coffee : public Beverage {
public:
    Coffee() : Beverage("Coffee") {}

    void brew() override {
        cout << "[Step 2] Brewing coffee beans..." << endl;
    }

    void addIngredient() override {
        cout << "[Step 4] Adding sugar and milk..." << endl;
    }
};


class MilkTea : public Beverage {
public:
    MilkTea() : Beverage("Milk Tea") {}

    void brew() override {
        cout << "[Step 2] Brewing tea leaves..." << endl;
    }

    void addIngredient() override {
        cout << "[Step 4] Adding milk and pearls..." << endl;
    }
};


class GreenTea : public Beverage {
public:
    GreenTea() : Beverage("Green Tea") {}

    void brew() override {
        cout << "[Step 2] Brewing green tea..." << endl;
    }

    void addIngredient() override {
        cout << "[Step 4] Adding honey..." << endl;
    }
};


class Mocha : public Beverage {
public:
    Mocha() : Beverage("Mocha") {}

    void brew() override {
        cout << "[Step 2] Brewing chocolate coffee..." << endl;
    }

    void addIngredient() override {
        cout << "[Step 4] Adding whipped cream..." << endl;
    }
};


/*
 * ==========================================
 * Design Patterns Used:
 * - Template Method Pattern: Fixed process in base class
 * - Polymorphism: brew() and addIngredient() vary by beverage
 * - Open-Closed Principle: Add new beverages without modifying existing code
 */


int main() {
    cout << "========== Beverage Making Demo ==========" << endl;

    // Make different beverages using same interface
    cout << "\n----- Coffee -----" << endl;
    Beverage* b1 = new Coffee();
    b1->make();
    delete b1;

    cout << "\n----- Milk Tea -----" << endl;
    Beverage* b2 = new MilkTea();
    b2->make();
    delete b2;

    cout << "\n----- Green Tea -----" << endl;
    Beverage* b3 = new GreenTea();
    b3->make();
    delete b3;

    cout << "\n----- Mocha -----" << endl;
    Beverage* b4 = new Mocha();
    b4->make();
    delete b4;

    // Using array to process multiple beverages
    cout << "\n----- Batch Processing -----" << endl;
    Beverage* beverages[] = { new Coffee(), new MilkTea(), new GreenTea(), new Mocha() };

    for (int i = 0; i < 4; i++) {
        cout << "\n=== Making " << beverages[i]->getName() << " ===" << endl;
        beverages[i]->make();
    }

    for (int i = 0; i < 4; i++) {
        delete beverages[i];
    }

    cout << "\n========== Summary ==========" << endl;
    cout << "Template Method: Fixed steps in base class (boil, pour)" << endl;
    cout << "Polymorphism: brew() and addIngredient() vary by beverage" << endl;
    cout << "Benefit: Easy to add new beverages without changing existing code" << endl;

    return 0;
}
