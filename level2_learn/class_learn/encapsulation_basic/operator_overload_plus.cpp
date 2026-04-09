#include <iostream>
#include <string>
using namespace std;

/*
 * ==========================================
 * 主题：加法运算符重载
 * ==========================================
 *
 * 运算符重载的目的：让自定义类型可以使用运算符进行操作
 * 使代码更直观、更符合直觉
 *
 * 两种方式：
 * 1. 成员函数重载
 * 2. 全局函数重载
 */

class Complex {
private:
    double real;    // 实部
    double imag;    // 虚部

public:
    // ==================== 构造函数 ====================
    Complex(double r = 0, double i = 0) : real(r), imag(i) {}

    // ==================== 1. 成员函数方式重载加法运算符 ====================
    // 语法：返回值 operator+(参数) { ... }
    Complex operator+(const Complex& c) {
        Complex temp;
        temp.real = this->real + c.real;
        temp.imag = this->imag + c.imag;
        return temp;
    }

    // ==================== 成员函数重载：复数 + double ====================
    Complex operator+(double d) {
        Complex temp;
        temp.real = this->real + d;
        temp.imag = this->imag;
        return temp;
    }

    // 显示信息
    void show() const {
        if (imag >= 0)
            cout << real << " + " << imag << "i" << endl;
        else
            cout << real << " - " << -imag << "i" << endl;
    }
};


// ==================== 2. 全局函数方式重载加法运算符 ====================
class Integer {
private:
    int value;

public:
    Integer(int v = 0) : value(v) {}

    // 需要声明为友元，或者提供getter
    int getValue() const { return value; }

    friend Integer operator+(const Integer& a, const Integer& b);
    friend Integer operator+(const Integer& a, int n);
    friend Integer operator+(int n, const Integer& a);
};

// 全局函数重载：Integer + Integer
Integer operator+(const Integer& a, const Integer& b) {
    return Integer(a.value + b.value);
}

// 全局函数重载：Integer + int
Integer operator+(const Integer& a, int n) {
    return Integer(a.value + n);
}

// 全局函数重载：int + Integer（需要单独重载，因为第一个参数不是类类型）
Integer operator+(int n, const Integer& a) {
    return Integer(n + a.value);
}


int main() {
    cout << "========== 加法运算符重载 ==========" << endl;

    // ==================== 成员函数重载示例 ====================
    cout << "\n----- 成员函数重载 -----" << endl;

    Complex c1(3, 4);
    Complex c2(1, 2);
    cout << "c1 = "; c1.show();
    cout << "c2 = "; c2.show();

    Complex c3 = c1 + c2;  // 调用 c1.operator+(c2)
    cout << "c1 + c2 = "; c3.show();

    Complex c4 = c1 + 5;   // 调用 c1.operator+(5)
    cout << "c1 + 5 = "; c4.show();

    // ==================== 全局函数重载示例 ====================
    cout << "\n----- 全局函数重载 -----" << endl;

    Integer i1(10);
    Integer i2(20);
    cout << "i1 = " << i1.getValue() << ", i2 = " << i2.getValue() << endl;

    Integer i3 = i1 + i2;  // operator+(i1, i2)
    cout << "i1 + i2 = " << i3.getValue() << endl;

    Integer i4 = i1 + 5;    // operator+(i1, 5)
    cout << "i1 + 5 = " << i4.getValue() << endl;

    Integer i5 = 3 + i2;    // operator+(3, i2) - 必须用全局函数
    cout << "3 + i2 = " << i5.getValue() << endl;

    // ==================== 总结 ====================
    cout << "\n----- 总结 -----" << endl;
    cout << "1. 成员函数重载: Class operator+(const Class& c)" << endl;
    cout << "2. 全局函数重载: operator+(const Class& a, const Class& b)" << endl;
    cout << "3. 当第一个操作数不是类类型时，必须用全局函数" << endl;
    cout << "4. 运算符重载不改变原有运算符的含义，只定义新的运算方式" << endl;

    return 0;
}
