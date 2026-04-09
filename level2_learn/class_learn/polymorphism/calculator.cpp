#include <iostream>
#include <string>
using namespace std;

/*
 * ==========================================
 * Calculator Demo: Two approaches
 * Approach 1: Normal (static polymorphism)
 * Approach 2: Polymorphism (dynamic polymorphism)
 * ==========================================
 */

// ==================== Approach 1: Normal ====================
class Calculator {
public:
    int add(int a, int b) { return a + b; }
    int subtract(int a, int b) { return a - b; }
    int multiply(int a, int b) { return a * b; }
    double divide(int a, int b) {
        if (b == 0) { cout << "[Error] Division by zero!" << endl; return 0; }
        return (double)a / b;
    }
};


// ==================== Approach 2: Polymorphism ====================

// Abstract base class
class Operation {
public:
    Operation(int a, int b) : numA(a), numB(b) {}
    virtual double getResult() = 0;
    virtual ~Operation() {}
    //在此代码中，派生类没有动态分配的资源，所以实际上不会出问题。
    //但这是一个好习惯——只要一个类要被用作多态基类（有虚函数），它的析构函数就应该是virtual的。
protected:
    int numA, numB;
};

class Add : public Operation {
public:
    Add(int a, int b) : Operation(a, b) {}
    double getResult() override { return numA + numB; }
};

class Subtract : public Operation {
public:
    Subtract(int a, int b) : Operation(a, b) {}
    double getResult() override { return numA - numB; }
};

class Multiply : public Operation {
public:
    Multiply(int a, int b) : Operation(a, b) {}
    double getResult() override { return numA * numB; }
};

class Divide : public Operation {
public:
    Divide(int a, int b) : Operation(a, b) {}
    double getResult() override {
        if (numB == 0) { cout << "[Error] Division by zero!" << endl; return 0; }
        return (double)numA / numB;
    }
};

class Mod : public Operation {
public:
    Mod(int a, int b) : Operation(a, b) {}
    double getResult() override {
        if (numB == 0) { cout << "[Error] Division by zero!" << endl; return 0; }
        return numA % numB;
    }
};

// Calculator wrapper using polymorphism
class CalculatorPro {
public:
    CalculatorPro(Operation* op) : operation(op) {}
    double calculate() { return operation->getResult(); }
    ~CalculatorPro() { delete operation; }
private:
    Operation* operation;
};


int main() {
    cout << "========== Calculator Demo ==========" << endl;

    // ==================== Approach 1: Normal ====================
    cout << "\n----- Approach 1: Normal -----" << endl;
    Calculator calc;
    cout << "10 + 5 = " << calc.add(10, 5) << endl;
    cout << "10 - 5 = " << calc.subtract(10, 5) << endl;
    cout << "10 * 5 = " << calc.multiply(10, 5) << endl;
    cout << "10 / 5 = " << calc.divide(10, 5) << endl;

    // ==================== Approach 2: Polymorphism ====================
    cout << "\n----- Approach 2: Polymorphism -----" << endl;
    Operation* ops[] = { new Add(10,5), new Subtract(10,5), new Multiply(10,5), new Divide(10,5), new Mod(10,5) };
    string names[] = { "Add", "Sub", "Mul", "Div", "Mod" };

    for (int i = 0; i < 5; i++) {
        cout << "10 " << names[i] << " 5 = " << ops[i]->getResult() << endl;
    }

    cout << "\n----- CalculatorPro Wrapper -----" << endl;
    CalculatorPro cp1(new Add(20, 8));
    CalculatorPro cp2(new Multiply(6, 7));
    cout << "20 + 8 = " << cp1.calculate() << endl;
    cout << "6 * 7 = " << cp2.calculate() << endl;

    cout << "\n========== Comparison ==========" << endl;
    cout << "Normal: Simple, but adding ops requires modifying Calculator class" << endl;
    cout << "Polymorphism: Extensible, just add new class. Uses base class pointer." << endl;

    for (int i = 0; i < 5; i++) delete ops[i];
    return 0;
}
