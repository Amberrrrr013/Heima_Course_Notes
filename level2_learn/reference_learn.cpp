#include<iostream>
using namespace std;

/*
 * C++ 三种参数传递方式详解
 * ========================
 *
 * 1. 值传递 (Pass by Value)
 *    - 传递参数的副本，函数内部操作的是原始数据的拷贝
 *    - 优点：安全，函数内部修改不影响外部
 *    - 缺点：拷贝开销大，不适合大型数据结构
 *    例：void func(int x) { x = 100; } // 外部变量不变
 *
 * 2. 指针传递 (Pass by Pointer)
 *    - 传递变量的地址，通过地址间接访问和修改外部变量
 *    - 优点：效率高，可修改外部变量，可传NULL
 *    - 缺点：需要判断空指针，语法不够直观
 *    例：void func(int* p) { *p = 100; } // 外部变量被修改
 *
 * 3. 引用传递 (Pass by Reference)
 *    - 传递变量的别名，函数内部操作的就是外部变量本身
 *    - 优点：效率高（无需拷贝），语法直观，可修改外部变量
 *    - 缺点：可能意外修改外部变量
 *    例：void func(int& r) { r = 100; } // 外部变量被修改
 *
 * 对比总结：
 * - 值传递：安全但效率低，适合小型数据
 * - 指针传递：效率高但需手动管理内存和空指针
 * - 引用传递：兼具安全性和效率，是C++推荐的传递方式
 */

// 值传递示例：交换失败，因为交换的是副本
void swap_value(int x, int y) {
    int temp = x;
    x = y;
    y = temp;
    // 注意：这里的交换只影响局部变量，不影响外部
}

// 指针传递示例：通过地址修改外部变量
void swap_pointer(int* x, int* y) {
    int temp = *x;
    *x = *y;
    *y = temp;
    // 通过解引用修改了外部变量的值
}

// 引用传递示例：直接操作外部变量
void swap_ref(int& x, int& y) {
    int temp = x;
    x = y;
    y = temp;
    // x和y就是外部变量的别名，修改它们即修改外部变量
}

int main() {
    // ============ 引用基础 ============
    // 引用必须初始化，一旦绑定就不能改变
    int a = 10;
    // int& b;  // 错误！引用必须初始化
    int& b = a;  // 引用b绑定到变量a，b是a的别名

    cout << "initialization: " << "int a=10; int& b=a;" << endl;
    cout << "a:" << a << endl;
    cout << "b:" << b << endl;

    // 对引用赋值就是修改它所绑定的变量
    b = 20;  // 等价于 a = 20
    cout << "after b=20;" << endl;
    cout << "a:" << a << endl;  // a也被改为20
    cout << "b:" << b << endl;

    // ============ 引用传递实现交换 ============
    int c = 10, d = 20;
    cout << "initialization: " << "int c=10; int d=20;" << endl;
    cout << "before swap: c=" << c << ", d=" << d << endl;

    // 引用传递：swap_ref内部直接操作c和d
    swap_ref(c, d);
    cout << "after swap_ref(c, d):" << endl;
    cout << "c:" << c << endl;  // c变为20
    cout << "d:" << d << endl;  // d变为10

    // 对比：值传递不会改变外部变量
    int e = 10, f = 20;
    swap_value(e, f);
    cout << "after swap_value(e, f): e=" << e << ", f=" << f << endl;  // 仍是10和20

    // 对比：指针传递可以改变外部变量
    int g = 10, h = 20;
    swap_pointer(&g, &h);  // 需要传入地址
    cout << "after swap_pointer(&g, &h): g=" << g << ", h=" << h << endl;  // 变为20和10

    return 0;
}