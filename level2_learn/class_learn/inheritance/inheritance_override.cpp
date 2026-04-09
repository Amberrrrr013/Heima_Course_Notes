#include <iostream>
using namespace std;

/*
 * ==========================================
 * 主题：方法重写（覆盖）
 * ==========================================
 *
 * 派生类可以重写基类的方法，改变行为
 * 使用 基类::方法名() 可以调用基类的原始方法
 */

class Base {
public:
    // ==================== 1. 普通方法 ====================
    void show() {
        cout << "[Base] 这是基类的show方法" << endl;
    }

    // ==================== 2. virtual方法（虚函数）====================
    // virtual 关键字允许派生类重写
    virtual void display() {
        cout << "[Base] 这是基类的display方法" << endl;
    }

    // ==================== 3.纯虚函数 ====================
    // 包含纯虚函数的类是抽象类，不能直接实例化
    virtual void render() = 0;  // = 0 表示纯虚
};


class Derived : public Base {
public:
    // ==================== 4. 重写基类方法（覆盖）====================
    // 如果基类方法是virtual，这里自动也是virtual
    void show() {
        cout << "[Derived] 这是派生类的show方法（重写）" << endl;
    }

    // 重写virtual方法
    void display() override {
        cout << "[Derived] 这是派生类的display方法（重写）" << endl;
    }

    // 重写纯虚函数
    void render() {
        cout << "[Derived] 实现纯虚函数render" << endl;
    }

    // ==================== 5. 调用基类的原始方法 ====================
    void callBaseMethod() {
        show();              // 调用自己的（重写后的）
        Base::show();        // 调用基类的原始方法
    }
};


int main() {
    cout << "========== 方法重写（覆盖）==========" << endl;

    Derived d;

    // ==================== 1. 普通方法重写 ====================
    cout << "\n----- 1. 普通方法重写 -----" << endl;
    d.show();           // 调用派生类的show
    d.Base::show();     // 调用基类的show

    // ==================== 2. virtual方法重写 ====================
    cout << "\n----- 2. virtual方法重写 -----" << endl;
    d.display();        // 调用派生类的display

    // ==================== 3. 基类指针指向派生类对象 ====================
    cout << "\n----- 3. 基类指针指向派生类 -----" << endl;
    Base* ptr = &d;
    ptr->show();        // 调用Base的show（普通方法）
    ptr->display();     // 调用Derived的display（virtual方法）

    // ==================== 4. virtual的作用 ====================
    cout << "\n----- 4. virtual的作用 -----" << endl;
    cout << "普通方法：指针类型决定调用哪个" << endl;
    cout << "virtual方法：实际对象决定调用哪个（多态）" << endl;

    // ==================== 5. override关键字 ====================
    cout << "\n----- 5. override关键字 -----" << endl;
    cout << "派生类方法后加 override，确保真的重写了基类方法" << endl;
    cout << "如果基类没有对应的virtual方法，编译器会报错" << endl;


    // ==================== 总结 ====================
    cout << "\n========== 总结 ==========" << endl;
    cout << "1. 普通方法：可以重写，但基类指针只看基类方法" << endl;
    cout << "2. virtual方法：基类指针调用派生类方法（多态）" << endl;
    cout << "3. 纯虚函数：virtual 返回类型 方法名() = 0;" << endl;
    cout << "4. override：派生类显式声明要重写基类方法" << endl;
    cout << "5. 基类::方法名()：在派生类中调用基类的原始方法" << endl;

    return 0;
}
