#include <iostream>
using namespace std;

/*
 * ==========================================
 * 主题：多态的基本语法
 * ==========================================
 *
 * 多态的分类：
 * 1. 静态多态（编译时多态）
 *    - 函数重载、运算符重载
 *    - 编译器在编译时确定调用哪个函数
 *
 * 2. 动态多态（运行时多态）
 *    - 虚函数 + 继承
 *    - 程序运行时根据实际对象类型确定调用哪个函数
 */

// ==================== 1. 静态多态：函数重载 ====================
class Calculator {
public:
    // 同名函数，不同参数，编译时确定
    int add(int a, int b) {
        cout << "[静态多态] add(int, int)" << endl;
        return a + b;
    }

    double add(double a, double b) {
        cout << "[静态多态] add(double, double)" << endl;
        return a + b;
    }

    int add(int a, int b, int c) {
        cout << "[静态多态] add(int, int, int)" << endl;
        return a + b + c;
    }
};


// ==================== 2. 动态多态：虚函数 ====================
class Shape {
public:
    // 虚函数：允许派生类重写，运行时多态
    virtual double getArea() {
        cout << "[Shape] 计算面积" << endl;
        return 0;
    }

    // 非虚函数：不能实现多态
    void showType() {
        cout << "[Shape] 这是一个形状" << endl;
    }
};

class Rectangle : public Shape {
public:
    Rectangle(double w, double h) : width(w), height(h) {}

    // 重写基类的虚函数
    double getArea() override {
        cout << "[Rectangle] 计算矩形面积" << endl;
        return width * height;
    }

private:
    double width;
    double height;
};

class Circle : public Shape {
public:
    Circle(double r) : radius(r) {}

    double getArea() override {
        cout << "[Circle] 计算圆形面积" << endl;
        return 3.14159 * radius * radius;
    }

private:
    double radius;
};


// ==================== 3. 多态的条件（重要） ====================
/*
 * 实现动态多态必须满足：
 * 1. 继承关系：派生类继承自基类
 * 2. 基类方法声明为 virtual
 * 3. 派生类重写（override）基类方法
 * 4. 通过基类指针或引用调用
 */

// 基类指针调用不同派生类
void printArea(Shape* shape) {
    shape->getArea();  // 运行时确定调用哪个版本
}

void printAreaRef(Shape& shape) {
    shape.getArea();   // 同样是多态调用
}


int main() {
    cout << "========== 多态的基本语法 ==========" << endl;

    // ==================== 1. 静态多态示例 ====================
    cout << "\n----- 1. 静态多态（函数重载）-----" << endl;
    Calculator calc;
    calc.add(1, 2);           // 调用 add(int, int)
    calc.add(1.5, 2.5);       // 调用 add(double, double)
    calc.add(1, 2, 3);        // 调用 add(int, int, int)

    // ==================== 2. 动态多态示例 ====================
    cout << "\n----- 2. 动态多态（虚函数）-----" << endl;
    Rectangle rect(5, 3);
    Circle circle(2);

    rect.getArea();   // 调用 Rectangle 版本
    circle.getArea(); // 调用 Circle 版本

    // ==================== 3. 基类指针实现多态 ====================
    cout << "\n----- 3. 基类指针实现多态 -----" << endl;
    Shape* shapes[] = {&rect, &circle};

    for (int i = 0; i < 2; i++) {
        shapes[i]->getArea();  // 同一个接口，不同行为
    }

    // ==================== 4. 多态条件验证 ====================
    cout << "\n----- 4. 多态条件验证 -----" << endl;
    cout << "1. 继承关系: Rectangle/Circle 继承自 Shape ✓" << endl;
    cout << "2. virtual: getArea() 在 Shape 中声明为 virtual ✓" << endl;
    cout << "3. override: Rectangle/Circle 重写了 getArea() ✓" << endl;
    cout << "4. 指针调用: 通过 Shape* 调用 ✓" << endl;

    // ==================== 总结 ====================
    cout << "\n========== 总结 ==========" << endl;
    cout << "静态多态：编译时确定（函数重载、运算符重载）" << endl;
    cout << "动态多态：运行时确定（虚函数 + 继承）" << endl;
    cout << "动态多态条件：继承 + virtual + override + 指针/引用调用" << endl;
    cout << "virtual 关键字：声明虚函数，支持运行时多态" << endl;
    cout << "override 关键字：显式声明重写基类虚函数（可选但推荐）" << endl;
}
