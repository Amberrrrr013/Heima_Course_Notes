#include <iostream>
using namespace std;

/*
 * ==========================================
 * 主题：成员函数和成员变量分开存储
 * ==========================================
 *
 * 在C++中，类的内存存储有这样的特点：
 * - 成员变量：每个对象各有自己的一份
 * - 成员函数：所有对象共享同一份（代码区）
 *
 * 这是因为函数代码是固定的，不需要每个对象都保存一份。
 */

class Person {
public:
    // 成员变量
    int age;       // 4字节
    int height;    // 4字节
    // 如果没有成员函数，类的大小就是 8字节（假设int占4字节）

    // 成员函数
    void showInfo() {
        cout << "age=" << age << ", height=" << height << endl;
    }

    // 带参数的成员函数
    void setInfo(int a, int h) {
        age = a;
        height = h;
    }
};


// 全局函数
void globalFunc() {
    cout << "全局函数" << endl;
}


int main() {
    cout << "========== 成员函数和成员变量分开存储 ==========" << endl;

    // ==================== 1. 验证成员变量独立存储 ====================
    cout << "\n----- 1. 成员变量独立存储 -----" << endl;

    Person p1, p2;
    p1.setInfo(20, 170);
    p2.setInfo(25, 180);

    cout << "p1的地址: " << &p1 << endl;
    cout << "p2的地址: " << &p2 << endl;
    cout << "p1.age的地址: " << &p1.age << endl;
    cout << "p2.age的地址: " << &p2.age << endl;
    // 地址不同，说明每个对象的成员变量是独立的

    // ==================== 2. 验证成员函数共享存储 ====================
    cout << "\n----- 2. 成员函数共享存储 -----" << endl;

    // 获取成员函数的地址（所有对象的函数地址相同）
    cout << "p1.showInfo地址: " << (void*)&Person::showInfo << endl;
    cout << "p2.showInfo地址: " << (void*)&Person::showInfo << endl;
    // 结果相同，说明所有对象共享同一份成员函数

    // ==================== 3. 类大小的计算 ====================
    cout << "\n----- 3. 类大小计算 -----" << endl;

    cout << "sizeof(Person) = " << sizeof(Person) << " 字节" << endl;
    // 注意：如果类没有成员函数，sizeof结果仍然包含成员变量
    // 只有成员函数不影响类的大小（存在代码区，不属于对象）

    cout << "sizeof(p1) = " << sizeof(p1) << " 字节" << endl;

    // ==================== 4. 验证结论 ====================
    cout << "\n----- 4. 结论 -----" << endl;
    cout << "- 成员变量：每个对象独立一份（堆/栈上）" << endl;
    cout << "- 成员函数：所有对象共享一份（代码区）" << endl;
    cout << "- sizeof只计算成员变量，不计算成员函数" << endl;

    return 0;
}
