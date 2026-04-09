#include <iostream>
#include <string>
using namespace std;

/*
 * ==========================================
 * 主题：多继承语法
 * ==========================================
 *
 * C++支持一个类继承多个基类
 * 语法：class 派生类 : 继承方式1 基类1, 继承方式2 基类2, ...
 */

class Engine {
public:
    string name = "发动机";

    void work() {
        cout << "发动机工作" << endl;
    }
};

class Wheel {
public:
    string name = "轮胎";

    void work() {
        cout << "轮胎转动" << endl;
    }
};


// ==================== 1. 多继承基本语法 ====================
class Car : public Engine, public Wheel {
public:
    string brand;

    Car(string b) : brand(b) {}

    void show() {
        cout << "品牌: " << brand << endl;
        cout << "继承自Engine的name: " << Engine::name << endl;
        cout << "继承自Wheel的name: " << Wheel::name << endl;
    }
};


class ElectricEngine {
public:
    int battery = 5000;

    void charge() {
        cout << "充电中...电池容量: " << battery << "mAh" << endl;
    }
};


// ==================== 2. 多继承的构造函数 ====================
class HybridCar : public Engine, public Wheel, public ElectricEngine {
public:
    string model;

    // 派生类构造必须调用所有基类的构造
    HybridCar(string m) : Engine(), Wheel(), ElectricEngine(), model(m) {
        cout << "[HybridCar构造] " << model << endl;
    }

    void show() {
        cout << "型号: " << model << endl;
        cout << "发动机: " << Engine::name << endl;
        cout << "轮胎: " << Wheel::name << endl;
        cout << "电池: " << battery << "mAh" << endl;
    }
};


class Base1 {
public:
    int var = 100;
    void show() { cout << "[Base1] show() var=" << var << endl; }
};

class Base2 {
public:
    int var = 200;
    void show() { cout << "[Base2] show() var=" << var << endl; }
};


// ==================== 3. 多继承的二义性 ====================
class MultiDerived : public Base1, public Base2 {
public:
    // var在Base1和Base2中都有，需要指定作用域
    // show()同样有同名，需要指定作用域
    void showAll() {
        cout << "Base1::var = " << Base1::var << endl;
        cout << "Base2::var = " << Base2::var << endl;
        Base1::show();
        Base2::show();
    }
};


int main() {
    cout << "========== 多继承 ==========" << endl;

    // ==================== 1. 基本多继承 ====================
    cout << "\n----- 1. 基本多继承 -----" << endl;
    Car car("宝马");
    car.show();
    car.Engine::work();
    car.Wheel::work();

    // ==================== 2. 多继承的构造函数 ====================
    cout << "\n----- 2. 多继承的构造顺序 -----" << endl;
    cout << "构造顺序: Base1 → Base2 → 派生类" << endl;
    HybridCar hc("比亚迪秦");

    // ==================== 3. 多继承的二义性 ====================
    cout << "\n----- 3. 多继承的二义性 -----" << endl;
    MultiDerived md;
    md.showAll();

    // ==================== 4. 多继承的优点和缺点 ====================
    cout << "\n----- 4. 多继承的利弊 -----" << endl;
    cout << "优点: 可以继承多个类的功能" << endl;
    cout << "缺点: " << endl;
    cout << "  - 二义性问题：多个基类有同名成员" << endl;
    cout << "  - 菱形继承问题：可能导致数据冗余" << endl;
    cout << "建议: 优先使用单继承，需要多继承时慎重设计" << endl;


    // ==================== 总结 ====================
    cout << "\n========== 总结 ==========" << endl;
    cout << "1. 语法: class 派生类 : public 基类1, public 基类2 { }" << endl;
    cout << "2. 构造顺序: 按声明顺序构造基类，再构造派生类" << endl;
    cout << "3. 二义性: 用 基类::成员 明确指定" << endl;
    cout << "4. 多继承会增加复杂度，谨慎使用" << endl;

    return 0;
}
