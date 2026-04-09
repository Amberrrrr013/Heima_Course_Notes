#include <iostream>
using namespace std;

/*
 * ==========================================
 * 主题：继承静态同名成员的处理
 * ==========================================
 *
 * 静态成员是被所有对象共享的，继承后只有一个副本
 *
 * 同名静成员变量的处理和普通成员变量类似
 * - 派生类静态成员隐藏基类静态成员
 * - 用 基类::静态成员 访问
 */

class Base {
public:
    static int staticVar;  // 声明

    static void staticFunc() {
        cout << "[Base] staticFunc() staticVar=" << staticVar << endl;
    }

    static void staticFunc(int a) {
        cout << "[Base] staticFunc(int a) a=" << a << endl;
    }
};

int Base::staticVar = 100;  // 定义（初始化）


class Derived : public Base {
public:
    // ==================== 1. 同名静态成员 ====================
    // 派生类的静态成员隐藏基类的静态成员
    static int staticVar;

    // 派生类也隐藏了基类的所有staticFunc
    static void staticFunc() {
        cout << "[Derived] staticFunc()" << endl;
    }
};

int Derived::staticVar = 200;


int main() {
    cout << "========== 继承静态同名成员 ==========" << endl;

    // ==================== 1. 通过类名访问 ====================
    cout << "\n----- 1. 通过类名访问 -----" << endl;
    cout << "Base::staticVar = " << Base::staticVar << endl;
    cout << "Derived::staticVar = " << Derived::staticVar << endl;
    cout << "注意：它们是两个不同的变量！" << endl;

    // ==================== 2. 通过对象访问 ====================
    cout << "\n----- 2. 通过对象访问 -----" << endl;
    Derived d;
    cout << "d.staticVar = " << d.staticVar << endl;           // 访问派生类的
    cout << "d.Base::staticVar = " << d.Base::staticVar << endl; // 访问基类的

    // ==================== 3. 静态成员函数 ====================
    cout << "\n----- 3. 静态成员函数 -----" << endl;
    Derived::staticFunc();        // 调用派生类的
    // Derived::staticFunc(10);    // 错误！被隐藏了
    Derived::Base::staticFunc();  // 调用基类的无参版本
    Derived::Base::staticFunc(10); // 调用基类的带参版本

    // ==================== 4. 通过基类指针访问 ====================
    cout << "\n----- 4. 通过基类指针访问 -----" << endl;
    Base* ptr = &d;
    ptr->staticFunc();   // 调用Base的版本

    // ==================== 5. 注意：共享vs独立 ====================
    cout << "\n----- 5. 重要区别 -----" << endl;
    cout << "普通成员变量：派生类和基类各自有一份" << endl;
    cout << "静态成员变量：无论多少个派生类，staticVar只有一份" << endl;
    cout << "但继承后同名静态成员：实际上有两个同名的staticVar" << endl;
    cout << "Base::staticVar 和 Derived::staticVar 是两个不同的变量！" << endl;


    // ==================== 总结 ====================
    cout << "\n========== 总结 ==========" << endl;
    cout << "1. 静态成员被所有对象共享" << endl;
    cout << "2. 继承后同名静态成员：Base::staticVar 和 Derived::staticVar 是两个变量" << endl;
    cout << "3. 访问方式：" << endl;
    cout << "   类名::成员  或  对象.成员  或  对象.Base::成员" << endl;
    cout << "4. 用 基类::静态成员 访问被隐藏的基类静态成员" << endl;

    return 0;
}
